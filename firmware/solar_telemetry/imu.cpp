// =============================================================================
// imu.cpp — BNO085 implementation
// =============================================================================

#include "imu.h"
#include "config.h"
#include <Adafruit_BNO08x.h>

static Adafruit_BNO08x bno(PIN_BNO085_RST);
static sh2_SensorValue_t sensor_value;
static bool s_present = false;
static float s_ax = 0.0f, s_ay = 0.0f, s_az = 0.0f;

bool imu_begin() {
    Serial.println("[IMU] Initializing BNO085...");

    // INT pin as input with pullup for interrupt-driven reads
    pinMode(PIN_BNO085_INT, INPUT_PULLUP);

    // Try I2C initialization (Wire already begun by board_init)
    if (!bno.begin_I2C(ADDR_BNO085)) {
        Serial.println("[IMU] BNO085 NOT FOUND at 0x4B — operating without IMU");
        s_present = false;
        return false;
    }

    // Enable linear acceleration report at 100 Hz (10 ms interval)
    if (!bno.enableReport(SH2_LINEAR_ACCELERATION, 10000)) { // 10000 µs = 100 Hz
        Serial.println("[IMU] WARNING: failed to enable SH2_LINEAR_ACCELERATION");
    } else {
        Serial.println("[IMU] SH2_LINEAR_ACCELERATION enabled @ 100 Hz");
    }

    // Enable rotation vector at 50 Hz (20 ms interval) — available for future use
    if (!bno.enableReport(SH2_ROTATION_VECTOR, 20000)) {
        Serial.println("[IMU] WARNING: failed to enable SH2_ROTATION_VECTOR");
    } else {
        Serial.println("[IMU] SH2_ROTATION_VECTOR enabled @ 50 Hz");
    }

    s_present = true;
    Serial.println("[IMU] BNO085 OK");
    return true;
}

bool imu_read(float *ax, float *ay, float *az) {
    if (!s_present) return false;

    if (!bno.getSensorEvent(&sensor_value)) return false;

    if (sensor_value.sensorId == SH2_LINEAR_ACCELERATION) {
        s_ax = sensor_value.un.linearAcceleration.x;
        s_ay = sensor_value.un.linearAcceleration.y;
        s_az = sensor_value.un.linearAcceleration.z;
        if (ax) *ax = s_ax;
        if (ay) *ay = s_ay;
        if (az) *az = s_az;
        return true;
    }
    return false;
}

float imu_magnitude() {
    if (!s_present) return 0.0f;
    return sqrtf(s_ax * s_ax + s_ay * s_ay + s_az * s_az);
}

bool imu_is_present() {
    return s_present;
}
