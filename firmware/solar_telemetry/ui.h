#pragma once

// =============================================================================
// ui.h — LVGL v8 tileview UI
//
// 4 tiles (horizontal swipe):
//   0: GAUGE   — large speed number + 3-axis accel bars
//   1: GRAPH   — scrolling speed chart (60 s)
//   2: TRIPS   — trip statistics from LittleFS
//   3: STATUS  — BLE/IMU/battery/Wi-Fi/firmware status
// =============================================================================

#include <Arduino.h>

extern "C" {
#include <lvgl.h>
}

/** Initialize LVGL and all UI tiles. Call after board_init(). */
void ui_init();

/** Call from main loop / UI task — drives LVGL timers. */
void ui_tick();

/** Update the speed display on the gauge tile (mph). */
void ui_update_speed(float mph);

/** Update the 3-axis acceleration bars on the gauge tile. */
void ui_update_accel(float ax, float ay, float az);

/**
 * Update the status tile fields.
 * @param ble_status  Human-readable BLE state string (e.g. "Connected", "Scanning...")
 * @param batt_v      Battery voltage in volts (read from AXP2101)
 * @param wifi_status Wi-Fi status string (e.g. "Connected", "SSID: MyNet")
 */
void ui_update_status(const char *ble_status, float batt_v, const char *wifi_status);

/** Append a speed sample to the scrolling graph tile. */
void ui_add_graph_point(float mph);

/** Update the trips tile with current trip statistics. */
void ui_update_trips(float dist_mi, float max_mph, float avg_mph,
                     uint32_t duration_s, int trip_count);

/** Update the OTA status row on the status tile. */
void ui_update_ota(const char* status);
