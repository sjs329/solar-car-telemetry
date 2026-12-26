#pragma once

// =============================================================================
// obd.h — NimBLE-Arduino client for Veepeak OBDCheck BLE
//
// State machine: SCAN → CONNECTING → AT_INIT → POLLING → DISCONNECTED
// Automatically scans, connects, inits, and polls 010D (vehicle speed).
//
// NOTE: We do NOT poll RPM (010C) for drive detection on the 2023 Tucson
// because EV mode reports RPM=0, making it indistinguishable from park.
// Use speed (010D) instead.
// =============================================================================

#include <Arduino.h>

/** Start BLE scanning for the Veepeak adapter. Call once from setup(). */
void obd_begin();

/** Returns true if currently connected and past AT init. */
bool obd_connected();

/**
 * Returns the last received vehicle speed in km/h.
 * Returns -1 if not connected or no valid reading yet.
 */
int obd_speed_kmh();

/**
 * Returns the last received vehicle speed in mph.
 * Returns -1.0f if not connected or no valid reading yet.
 */
float obd_speed_mph();

/** Call periodically from the sensor task to drive the BLE state machine. */
void obd_tick();
