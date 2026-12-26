#pragma once

// =============================================================================
// imu.h — BNO085 (via Adafruit_BNO08x) wrapper
//
// Reports SH2_LINEAR_ACCELERATION @ 100 Hz (gravity already subtracted).
// Handles graceful absence of the sensor.
// =============================================================================

#include <Arduino.h>

/**
 * Initialize the BNO085.
 * Wire.begin() must already have been called by board_init().
 * Returns false if sensor is not found — caller should degrade gracefully.
 */
bool imu_begin();

/**
 * Read the latest linear acceleration report.
 * Returns true if a new sample was available, false otherwise.
 * ax/ay/az are in m/s² with gravity removed.
 */
bool imu_read(float *ax, float *ay, float *az);

/**
 * Returns the magnitude (√(ax²+ay²+az²)) of the last reading.
 * Returns 0.0 if the IMU is not initialized.
 */
float imu_magnitude();

/** Returns true if the IMU was successfully initialized. */
bool imu_is_present();
