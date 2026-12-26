// =============================================================================
// solar_telemetry.ino — Main sketch
//
// Waveshare ESP32-S3-Touch-LCD-3.5 (board rev "3.5": ST7796 + FT6336 touch)
//
// Architecture:
//   Core 0 — task_sensors: IMU @ 100 Hz, OBD-II polling, state machine
//   Core 1 — task_ui:      LVGL rendering, LittleFS writes, trip logging
//
// State machine:
//   STATE_SLEEP          → deep sleep; BNO085 INT (GPIO 17) triggers wake
//   STATE_DRIVING        → sensors active, logging
//   STATE_PARKED_UPLOAD  → motion stopped; upload pending files via Wi-Fi
// =============================================================================

#include <Arduino.h>
#include "config.h"
#include "board_init.h"
#include "imu.h"
#include "obd.h"
#include "ui.h"
#include "logger.h"
#include "uploader.h"
#include "ota.h"
#include <esp_sleep.h>

// ---------------------------------------------------------------------------
// System state
// ---------------------------------------------------------------------------
enum SystemState {
    STATE_SLEEP,
    STATE_DRIVING,
    STATE_PARKED_UPLOAD
};

static volatile SystemState g_state = STATE_DRIVING; // start awake after boot

// ---------------------------------------------------------------------------
// Shared sensor globals (protected by g_mutex)
// ---------------------------------------------------------------------------
static SemaphoreHandle_t g_mutex;

static volatile float    g_speed_mph  = -1.0f;
static volatile float    g_accel_x    = 0.0f;
static volatile float    g_accel_y    = 0.0f;
static volatile float    g_accel_z    = 0.0f;
static volatile float    g_batt_v     = 0.0f;

// Trip accumulation (guarded by g_mutex)
static float    g_trip_dist_mi    = 0.0f;
static float    g_trip_max_mph    = 0.0f;
static float    g_trip_sum_mph    = 0.0f;
static uint32_t g_trip_samples    = 0;
static uint32_t g_trip_start_ms   = 0;
static int      g_trip_count      = 0;

// ---------------------------------------------------------------------------
// Approximate OBD poll interval constant for distance calculation
// (OBD polls at ~100 ms; actual arrival may vary)
// ---------------------------------------------------------------------------
static constexpr float POLL_INTERVAL_MS_APPROX = 100.0f;

// ---------------------------------------------------------------------------
// AXP2101 battery voltage read (register 0x78 high byte + 0x79 low nibble)
// Called from sensor task (I2C already set up)
// ---------------------------------------------------------------------------
static float read_battery_voltage() {
    // AXP2101 VBAT ADC: registers 0x78 (high) and 0x79 (low)
    // Result in mV: (high << 4 | low) * 1.1 mV per LSB
    uint8_t hi = i2c_read_reg(ADDR_AXP2101, 0x78);
    uint8_t lo = i2c_read_reg(ADDR_AXP2101, 0x79);
    if (hi == 0xFF && lo == 0xFF) return 0.0f; // device absent
    uint16_t raw = ((uint16_t)hi << 4) | (lo & 0x0F);
    return (float)raw * 1.1f / 1000.0f; // volts
}

// ---------------------------------------------------------------------------
// State transition helper with Serial logging
// ---------------------------------------------------------------------------
static void set_state(SystemState next) {
    if (g_state == next) return;
    const char *names[] = { "SLEEP", "DRIVING", "PARKED_UPLOAD" };
    Serial.printf("[State] %s → %s\n", names[g_state], names[next]);
    g_state = next;
}

// ---------------------------------------------------------------------------
// Enter deep sleep — wake on BNO085 INT rising edge (GPIO 17)
// ---------------------------------------------------------------------------
static void enter_deep_sleep() {
    Serial.println("[Sleep] Entering deep sleep — wake on BNO085 INT (GPIO 17)");
    logger_close_trip();
    Serial.flush();
    delay(100);
    esp_sleep_enable_ext0_wakeup(GPIO_NUM_17, 1); // HIGH = motion interrupt
    esp_deep_sleep_start();
    // Does not return
}

// ---------------------------------------------------------------------------
// task_sensors — Core 0
// IMU reads @ 100 Hz, OBD polling, state transitions
// ---------------------------------------------------------------------------
static void task_sensors(void *param) {
    (void)param;

    // Initialize IMU (Wire already up from board_init)
    bool imu_ok = imu_begin();

    // Initialize OBD BLE client
    obd_begin();

    // Parked timer
    uint32_t parked_since_ms  = 0;
    bool     parked_timer_running = false;
    uint32_t last_batt_read_ms = 0;
    uint32_t last_log_ms       = 0;
    uint32_t last_graph_ms     = 0;

    Serial.println("[Sensors] Task started on Core 0");

    for (;;) {
        uint32_t now = millis();

        // --- Read IMU ---
        float ax = 0, ay = 0, az = 0;
        bool new_imu = imu_ok && imu_read(&ax, &ay, &az);
        float mag = imu_magnitude();

        // --- Drive OBD state machine ---
        obd_tick();
        int   spd_kmh = obd_speed_kmh();
        float spd_mph = obd_speed_mph();

        // --- Battery voltage (every 5 s) ---
        if (now - last_batt_read_ms > 5000) {
            float v = read_battery_voltage();
            xSemaphoreTake(g_mutex, portMAX_DELAY);
            if (v > 0.0f) g_batt_v = v;
            xSemaphoreGive(g_mutex);
            last_batt_read_ms = now;
        }

        // --- Update shared globals ---
        xSemaphoreTake(g_mutex, portMAX_DELAY);
        if (new_imu) { g_accel_x = ax; g_accel_y = ay; g_accel_z = az; }
        g_speed_mph = spd_mph;
        xSemaphoreGive(g_mutex);

        // --- State machine ---
        switch (g_state) {
            case STATE_SLEEP:
                // Should not reach here (we went to deep sleep); restart driving
                set_state(STATE_DRIVING);
                break;

            case STATE_DRIVING: {
                bool moving = (spd_kmh > 0) || (mag > MOTION_THRESHOLD_MS2);

                if (moving) {
                    parked_timer_running = false;
                    parked_since_ms = 0;

                    // Update trip accumulator
                    xSemaphoreTake(g_mutex, portMAX_DELAY);
                    if (spd_mph > 0.0f) {
                        if (spd_mph > g_trip_max_mph) g_trip_max_mph = spd_mph;
                        g_trip_sum_mph += spd_mph;
                        g_trip_samples++;
                        // Approximate distance: speed × time (1/10 Hz poll interval)
                        g_trip_dist_mi += spd_mph * (POLL_INTERVAL_MS_APPROX / 3600000.0f);
                    }
                    xSemaphoreGive(g_mutex);
                } else {
                    if (!parked_timer_running) {
                        parked_timer_running = true;
                        parked_since_ms = now;
                        Serial.println("[State] No motion — parked timer started");
                    }
                    if (now - parked_since_ms > (uint32_t)PARKED_TIMEOUT_SEC * 1000) {
                        logger_close_trip();
                        set_state(STATE_PARKED_UPLOAD);
                        parked_timer_running = false;
                    }
                }
                break;
            }

            case STATE_PARKED_UPLOAD:
                // Upload is handled in task_ui to avoid BLE + Wi-Fi stack conflicts
                // task_ui will transition back to SLEEP after upload
                break;
        }

        // 10 ms loop = 100 Hz ceiling
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

// ---------------------------------------------------------------------------
// task_ui — Core 1
// LVGL rendering, trip logging, upload trigger
// ---------------------------------------------------------------------------
static void task_ui(void *param) {
    (void)param;

    // Initialize LVGL + tileview (display already on from board_init)
    ui_init();

    uint32_t last_log_ms  = 0;
    uint32_t last_graph_ms = 0;
    uint32_t upload_done_ms = 0;
    bool     upload_pending = false;

    Serial.println("[UI] Task started on Core 1");

    for (;;) {
        uint32_t now = millis();

        // Read shared globals
        xSemaphoreTake(g_mutex, portMAX_DELAY);
        float spd_mph = g_speed_mph;
        float ax = g_accel_x, ay = g_accel_y, az = g_accel_z;
        float batt_v = g_batt_v;
        SystemState cur_state = g_state;
        xSemaphoreGive(g_mutex);

        // Update UI
        ui_update_speed(spd_mph);
        ui_update_accel(ax, ay, az);

        const char *ble_str  = obd_connected() ? "Connected" : "Scanning...";
        const char *wifi_str = "--";
        ui_update_status(ble_str, batt_v, wifi_str);

        // Update graph (1 Hz)
        if (now - last_graph_ms > 1000) {
            ui_add_graph_point(spd_mph);
            last_graph_ms = now;
        }

        // Log data while driving (1 Hz, ~1 record/s)
        if (cur_state == STATE_DRIVING && now - last_log_ms > 1000) {
            uint32_t ts = now / 1000;
            logger_record(ts, spd_mph < 0 ? 0 : spd_mph, ax, ay, az);

            // Update trip stats on tile
            xSemaphoreTake(g_mutex, portMAX_DELAY);
            float d  = g_trip_dist_mi;
            float mx = g_trip_max_mph;
            float av = g_trip_samples > 0 ? g_trip_sum_mph / g_trip_samples : 0;
            uint32_t dur = g_trip_start_ms > 0 ? (now - g_trip_start_ms) / 1000 : 0;
            int tc = g_trip_count;
            xSemaphoreGive(g_mutex);
            ui_update_trips(d, mx, av, dur, tc);

            last_log_ms = now;
        }

        // Handle PARKED_UPLOAD state: run upload then go to sleep
        if (cur_state == STATE_PARKED_UPLOAD && !upload_pending) {
            upload_pending = true;
            Serial.println("[UI] Triggering upload...");
            uploader_run(); // blocks until upload + OTA window complete or timeout
            ui_update_ota(ota_status_str()); // show final OTA status before sleep
            Serial.println("[UI] Upload complete — entering deep sleep");
            upload_pending = false;

            // Reset trip accumulators for next drive
            xSemaphoreTake(g_mutex, portMAX_DELAY);
            g_trip_count++;
            g_trip_dist_mi  = 0;
            g_trip_max_mph  = 0;
            g_trip_sum_mph  = 0;
            g_trip_samples  = 0;
            g_trip_start_ms = 0;
            xSemaphoreGive(g_mutex);

            enter_deep_sleep(); // does not return
        }

        // Drive LVGL
        ui_tick();

        vTaskDelay(pdMS_TO_TICKS(5)); // 200 Hz ceiling for UI
    }
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("\n[Boot] Solar Telemetry v" FIRMWARE_VERSION);
    Serial.printf("[Boot] Wake reason: %d\n", (int)esp_sleep_get_wakeup_cause());

    // Create mutex before tasks
    g_mutex = xSemaphoreCreateMutex();

    // Initialize board hardware (I2C, TCA9554, AXP2101, display, backlight)
    if (!board_init()) {
        Serial.println("[Boot] board_init FAILED — halting");
        for (;;) delay(1000);
    }

    // Mount filesystem
    if (!logger_begin()) {
        Serial.println("[Boot] WARNING: LittleFS unavailable — logging disabled");
    }

    // Record trip start time
    g_trip_start_ms = millis();
    g_trip_count    = 0; // TODO: persist across reboots in LittleFS

    Serial.println("[Boot] Starting FreeRTOS tasks...");

    // Core 0: sensors (IMU + OBD)
    xTaskCreatePinnedToCore(task_sensors, "sensors", 8192, nullptr, 2, nullptr, 0);

    // Core 1: UI + logging + upload
    xTaskCreatePinnedToCore(task_ui, "ui", 16384, nullptr, 1, nullptr, 1);

    Serial.println("[Boot] Setup complete");
}

// ---------------------------------------------------------------------------
// loop() — idle; all work is in FreeRTOS tasks
// ---------------------------------------------------------------------------
void loop() {
    vTaskDelay(pdMS_TO_TICKS(1000));
}
