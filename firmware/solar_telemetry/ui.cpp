// =============================================================================
// ui.cpp — LVGL v8 tileview implementation
// =============================================================================

#include "ui.h"
#include "board_init.h"
#include "config.h"

// ---------------------------------------------------------------------------
// LVGL display buffer — use PSRAM if available
// ---------------------------------------------------------------------------
static lv_disp_draw_buf_t s_draw_buf;
static lv_color_t *s_buf1 = nullptr;
static lv_color_t *s_buf2 = nullptr;

// LovyanGFX flush callback
static void disp_flush(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *color_p) {
    display.startWrite();
    display.setAddrWindow(area->x1, area->y1,
                          area->x2 - area->x1 + 1,
                          area->y2 - area->y1 + 1);
    display.writePixels((lgfx::rgb565_t*)color_p,
                        (area->x2 - area->x1 + 1) * (area->y2 - area->y1 + 1));
    display.endWrite();
    lv_disp_flush_ready(drv);
}

// 1 ms tick source — called from lv_tick_inc in a hw timer
static hw_timer_t *s_lvgl_timer = nullptr;
static void IRAM_ATTR lvgl_tick_isr() {
    lv_tick_inc(1);
}

// ---------------------------------------------------------------------------
// Tile widget handles
// ---------------------------------------------------------------------------
static lv_obj_t *s_tileview    = nullptr;

// Tile 0 — GAUGE
static lv_obj_t *s_tile_gauge  = nullptr;
static lv_obj_t *s_lbl_speed   = nullptr;
static lv_obj_t *s_lbl_unit    = nullptr;
static lv_obj_t *s_bar_x       = nullptr;
static lv_obj_t *s_bar_y       = nullptr;
static lv_obj_t *s_bar_z       = nullptr;
static lv_obj_t *s_lbl_x       = nullptr;
static lv_obj_t *s_lbl_y       = nullptr;
static lv_obj_t *s_lbl_z       = nullptr;

// Tile 1 — GRAPH
static lv_obj_t *s_tile_graph  = nullptr;
static lv_obj_t *s_chart       = nullptr;
static lv_chart_series_t *s_speed_series = nullptr;

// Tile 2 — TRIPS
static lv_obj_t *s_tile_trips  = nullptr;
static lv_obj_t *s_lbl_trips   = nullptr;

// Tile 3 — STATUS
static lv_obj_t *s_tile_status = nullptr;
static lv_obj_t *s_lbl_status  = nullptr;
static char s_ota_status[48]   = "OTA: Idle";

// ---------------------------------------------------------------------------
// Helper: create a labeled section separator
// ---------------------------------------------------------------------------
static lv_obj_t *create_label(lv_obj_t *parent, const char *text,
                               lv_align_t align, int x, int y,
                               const lv_font_t *font = &lv_font_montserrat_14) {
    lv_obj_t *lbl = lv_label_create(parent);
    lv_label_set_text(lbl, text);
    lv_obj_set_style_text_font(lbl, font, 0);
    lv_obj_set_style_text_color(lbl, lv_color_white(), 0);
    lv_obj_align(lbl, align, x, y);
    return lbl;
}

// ---------------------------------------------------------------------------
// Tile 0: GAUGE
// ---------------------------------------------------------------------------
static void build_tile_gauge(lv_obj_t *tile) {
    lv_obj_set_style_bg_color(tile, lv_color_black(), 0);

    // Large speed number (top half)
    s_lbl_speed = lv_label_create(tile);
    lv_label_set_text(s_lbl_speed, "--");
    lv_obj_set_style_text_font(s_lbl_speed, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_color(s_lbl_speed, lv_color_make(0, 230, 255), 0);
    lv_obj_align(s_lbl_speed, LV_ALIGN_TOP_MID, 0, 40);

    s_lbl_unit = create_label(tile, "mph", LV_ALIGN_TOP_MID, 0, 105,
                              &lv_font_montserrat_24);
    lv_obj_set_style_text_color(s_lbl_unit, lv_color_make(180, 180, 180), 0);

    // Separator line
    lv_obj_t *line = lv_obj_create(tile);
    lv_obj_set_size(line, 280, 2);
    lv_obj_align(line, LV_ALIGN_TOP_MID, 0, 148);
    lv_obj_set_style_bg_color(line, lv_color_make(60, 60, 60), 0);
    lv_obj_clear_flag(line, LV_OBJ_FLAG_SCROLLABLE);

    // Accel bar labels
    static const char *axis_names[] = { "X", "Y", "Z" };
    lv_obj_t **bars[]  = { &s_bar_x, &s_bar_y, &s_bar_z };
    lv_obj_t **lbls[]  = { &s_lbl_x, &s_lbl_y, &s_lbl_z };
    int bar_y_start = 170;

    for (int i = 0; i < 3; i++) {
        int y_pos = bar_y_start + i * 90;

        // Axis label
        lv_obj_t *albl = create_label(tile, axis_names[i], LV_ALIGN_TOP_LEFT, 15, y_pos);
        (void)albl;

        // Bar (range ±2g = ±19.6 m/s², mapped to -100..100 internally)
        *bars[i] = lv_bar_create(tile);
        lv_obj_set_size(*bars[i], 240, 28);
        lv_obj_align(*bars[i], LV_ALIGN_TOP_MID, 10, y_pos);
        lv_bar_set_range(*bars[i], -200, 200); // ±2g × 100
        lv_bar_set_value(*bars[i], 0, LV_ANIM_OFF);
        lv_obj_set_style_bg_color(*bars[i], lv_color_make(40, 40, 40), 0);
        lv_obj_set_style_bg_color(*bars[i], lv_color_make(0, 180, 255),
                                   LV_PART_INDICATOR);

        // Value label
        *lbls[i] = create_label(tile, "0.00 m/s²", LV_ALIGN_TOP_LEFT, 265, y_pos + 6);
    }
}

// ---------------------------------------------------------------------------
// Tile 1: GRAPH (scrolling speed chart, 60 s × 1 point/s = 60 points)
// ---------------------------------------------------------------------------
static void build_tile_graph(lv_obj_t *tile) {
    lv_obj_set_style_bg_color(tile, lv_color_black(), 0);

    create_label(tile, "Speed (mph) — last 60 s",
                 LV_ALIGN_TOP_MID, 0, 10, &lv_font_montserrat_14);

    s_chart = lv_chart_create(tile);
    lv_obj_set_size(s_chart, 300, 340);
    lv_obj_align(s_chart, LV_ALIGN_TOP_MID, 0, 40);
    lv_chart_set_type(s_chart, LV_CHART_TYPE_LINE);
    lv_chart_set_range(s_chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
    lv_chart_set_point_count(s_chart, 60);
    lv_obj_set_style_bg_color(s_chart, lv_color_make(20, 20, 20), 0);
    lv_obj_set_style_line_color(s_chart, lv_color_make(60, 60, 60), LV_PART_MAIN);

    s_speed_series = lv_chart_add_series(s_chart, lv_color_make(0, 230, 255),
                                          LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_set_all_value(s_chart, s_speed_series, 0);

    create_label(tile, "0", LV_ALIGN_BOTTOM_LEFT, 10, -10);
    create_label(tile, "60s ago", LV_ALIGN_BOTTOM_LEFT, 10, 10);
    create_label(tile, "now", LV_ALIGN_BOTTOM_RIGHT, -10, 10);
}

// ---------------------------------------------------------------------------
// Tile 2: TRIPS
// ---------------------------------------------------------------------------
static void build_tile_trips(lv_obj_t *tile) {
    lv_obj_set_style_bg_color(tile, lv_color_black(), 0);
    create_label(tile, "Trip Statistics", LV_ALIGN_TOP_MID, 0, 10,
                 &lv_font_montserrat_24);

    s_lbl_trips = lv_label_create(tile);
    lv_label_set_text(s_lbl_trips,
        "Distance:   -- mi\n"
        "Max Speed:  -- mph\n"
        "Avg Speed:  -- mph\n"
        "Duration:   --:--\n"
        "Trip Count: --");
    lv_obj_set_style_text_font(s_lbl_trips, &lv_font_montserrat_18, 0);
    lv_obj_set_style_text_color(s_lbl_trips, lv_color_white(), 0);
    lv_label_set_long_mode(s_lbl_trips, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(s_lbl_trips, 300);
    lv_obj_align(s_lbl_trips, LV_ALIGN_TOP_LEFT, 10, 60);
    lv_obj_set_style_text_line_space(s_lbl_trips, 10, 0);
}

// ---------------------------------------------------------------------------
// Tile 3: STATUS
// ---------------------------------------------------------------------------
static void build_tile_status(lv_obj_t *tile) {
    lv_obj_set_style_bg_color(tile, lv_color_black(), 0);
    create_label(tile, "System Status", LV_ALIGN_TOP_MID, 0, 10,
                 &lv_font_montserrat_24);

    s_lbl_status = lv_label_create(tile);
    lv_label_set_text(s_lbl_status,
        "BLE:      Scanning...\n"
        "IMU:      Initializing\n"
        "Battery:  --.- V\n"
        "Wi-Fi:    --\n"
        "OTA:      Idle\n"
        "Upload:   Never\n"
        "Firmware: v" FIRMWARE_VERSION);
    lv_obj_set_style_text_font(s_lbl_status, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(s_lbl_status, lv_color_white(), 0);
    lv_label_set_long_mode(s_lbl_status, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(s_lbl_status, 300);
    lv_obj_align(s_lbl_status, LV_ALIGN_TOP_LEFT, 10, 60);
    lv_obj_set_style_text_line_space(s_lbl_status, 10, 0);
}

// ---------------------------------------------------------------------------
// Public API
// ---------------------------------------------------------------------------

void ui_init() {
    lv_init();

    // Allocate draw buffers in PSRAM (prefer) or internal RAM
    size_t buf_size = DISPLAY_WIDTH * 20;
    s_buf1 = (lv_color_t*)heap_caps_malloc(buf_size * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);
    s_buf2 = (lv_color_t*)heap_caps_malloc(buf_size * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);
    if (!s_buf1) s_buf1 = (lv_color_t*)malloc(buf_size * sizeof(lv_color_t));
    if (!s_buf2) s_buf2 = (lv_color_t*)malloc(buf_size * sizeof(lv_color_t));

    lv_disp_draw_buf_init(&s_draw_buf, s_buf1, s_buf2, buf_size);

    static lv_disp_drv_t drv;
    lv_disp_drv_init(&drv);
    drv.hor_res  = DISPLAY_WIDTH;
    drv.ver_res  = DISPLAY_HEIGHT;
    drv.flush_cb = disp_flush;
    drv.draw_buf = &s_draw_buf;
    lv_disp_drv_register(&drv);

    // 1 ms hardware timer for lv_tick_inc
    s_lvgl_timer = timerBegin(0, 80, true);       // 80 MHz / 80 = 1 MHz
    timerAttachInterrupt(s_lvgl_timer, &lvgl_tick_isr, true);
    timerAlarmWrite(s_lvgl_timer, 1000, true);    // 1000 µs = 1 ms
    timerAlarmEnable(s_lvgl_timer);

    // Build tileview
    s_tileview = lv_tileview_create(lv_scr_act());
    lv_obj_set_style_bg_color(s_tileview, lv_color_black(), 0);
    lv_obj_set_size(s_tileview, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    lv_obj_align(s_tileview, LV_ALIGN_TOP_LEFT, 0, 0);

    // Add 4 tiles (column 0..3, row 0)
    s_tile_gauge  = lv_tileview_add_tile(s_tileview, 0, 0, LV_DIR_RIGHT);
    s_tile_graph  = lv_tileview_add_tile(s_tileview, 1, 0, LV_DIR_HOR);
    s_tile_trips  = lv_tileview_add_tile(s_tileview, 2, 0, LV_DIR_HOR);
    s_tile_status = lv_tileview_add_tile(s_tileview, 3, 0, LV_DIR_LEFT);

    build_tile_gauge(s_tile_gauge);
    build_tile_graph(s_tile_graph);
    build_tile_trips(s_tile_trips);
    build_tile_status(s_tile_status);

    // Start on gauge tile
    lv_obj_set_tile_id(s_tileview, 0, 0, LV_ANIM_OFF);

    Serial.println("[UI] LVGL tileview initialized (4 tiles)");
}

void ui_tick() {
    lv_timer_handler();
}

void ui_update_speed(float mph) {
    if (!s_lbl_speed) return;
    if (mph < 0.0f) {
        lv_label_set_text(s_lbl_speed, "--");
    } else {
        lv_label_set_text_fmt(s_lbl_speed, "%.0f", mph);
    }
}

void ui_update_accel(float ax, float ay, float az) {
    if (!s_bar_x) return;
    // Scale: ±2g = ±19.62 m/s² → map to ±200 bar units
    auto scale = [](float a) -> int32_t {
        int32_t v = (int32_t)(a / 19.62f * 200.0f);
        if (v >  200) v =  200;
        if (v < -200) v = -200;
        return v;
    };

    lv_bar_set_value(s_bar_x, scale(ax), LV_ANIM_OFF);
    lv_bar_set_value(s_bar_y, scale(ay), LV_ANIM_OFF);
    lv_bar_set_value(s_bar_z, scale(az), LV_ANIM_OFF);

    if (s_lbl_x) lv_label_set_text_fmt(s_lbl_x, "%.2f", ax);
    if (s_lbl_y) lv_label_set_text_fmt(s_lbl_y, "%.2f", ay);
    if (s_lbl_z) lv_label_set_text_fmt(s_lbl_z, "%.2f", az);
}

void ui_update_status(const char *ble_status, float batt_v, const char *wifi_status) {
    if (!s_lbl_status) return;

    static char last_upload[32] = "Never";
    // last_upload would be updated by uploader module via a separate setter if needed

    lv_label_set_text_fmt(s_lbl_status,
        "BLE:      %s\n"
        "IMU:      %s\n"
        "Battery:  %.2f V\n"
        "Wi-Fi:    %s\n"
        "OTA:      %s\n"
        "Upload:   %s\n"
        "Firmware: v" FIRMWARE_VERSION,
        ble_status,
        "OK",
        batt_v,
        wifi_status,
        s_ota_status,
        last_upload);
}

void ui_add_graph_point(float mph) {
    if (!s_speed_series || !s_chart) return;
    lv_chart_set_next_value(s_chart, s_speed_series,
                            mph < 0.0f ? 0 : (lv_coord_t)mph);
    lv_chart_refresh(s_chart);
}

void ui_update_trips(float dist_mi, float max_mph, float avg_mph,
                     uint32_t duration_s, int trip_count) {
    if (!s_lbl_trips) return;
    uint32_t mins = duration_s / 60;
    uint32_t secs = duration_s % 60;
    lv_label_set_text_fmt(s_lbl_trips,
        "Distance:   %.1f mi\n"
        "Max Speed:  %.0f mph\n"
        "Avg Speed:  %.0f mph\n"
        "Duration:   %02u:%02u\n"
        "Trip Count: %d",
        dist_mi, max_mph, avg_mph, mins, secs, trip_count);
}

void ui_update_ota(const char* status) {
    if (!status) return;
    snprintf(s_ota_status, sizeof(s_ota_status), "%s", status);
}
