#pragma once

// =============================================================================
// config.h — User-editable configuration for solar car telemetry firmware
// Edit ONLY this file to match your environment.
// =============================================================================

// --- Pin assignments (Waveshare ESP32-S3-Touch-LCD-3.5, board rev "3.5") ---
#define PIN_BACKLIGHT     6   // PWM backlight control
#define PIN_I2C_SDA       8   // Shared I2C bus SDA
#define PIN_I2C_SCL       7   // Shared I2C bus SCL
#define PIN_BNO085_INT    17  // BNO085 interrupt (RTC-capable, used for deep sleep wake)
#define PIN_BNO085_RST    21  // BNO085 hardware reset
#define PIN_LCD_SCK       12  // SPI clock
#define PIN_LCD_MOSI      11  // SPI MOSI
#define PIN_LCD_MISO      13  // SPI MISO
#define PIN_LCD_CS        10  // SPI chip select
#define PIN_LCD_DC        9   // SPI data/command
// LCD RST is routed through TCA9554 I/O expander EXIO1, NOT a direct GPIO.
// Touch INT: GPIO 1 — TODO: verify pin against PCB silkscreen

// --- I2C device addresses ---
#define ADDR_AXP2101      0x34  // PMIC
#define ADDR_TCA9554      0x20  // I/O expander (MUST init before LCD)
#define ADDR_BNO085       0x4B  // External IMU
#define ADDR_FT6336       0x38  // Touchscreen controller
#define ADDR_PCF85063     0x51  // RTC
#define ADDR_QMI8658      0x6B  // Onboard IMU (not used for telemetry)
#define ADDR_ES8311       0x18  // Audio codec (not used)

// --- OBD-II BLE (Veepeak OBDCheck BLE) ---
#define OBD_SERVICE_UUID  "0000fff0-0000-1000-8000-00805f9b34fb"
#define OBD_RX_UUID       "0000fff1-0000-1000-8000-00805f9b34fb"  // Notify (responses from adapter)
#define OBD_TX_UUID       "0000fff2-0000-1000-8000-00805f9b34fb"  // Write (commands to adapter)

// --- Wi-Fi credentials (REQUIRED: fill in before flashing) ---
#define WIFI_SSID         "YOUR_WIFI_SSID"
#define WIFI_PASSWORD     "YOUR_WIFI_PASSWORD"

// --- Home Assistant webhook (REQUIRED: fill in before flashing) ---
// Example: "http://homeassistant.local:8123/api/webhook/car_telemetry"
#define HA_WEBHOOK_URL    "http://homeassistant.local:8123/api/webhook/car_telemetry"

// --- Motion / parking thresholds ---
#define MOTION_THRESHOLD_MS2     0.15f  // m/s² — below this = parked
#define PARKED_TIMEOUT_SEC       120    // 2 min of no motion → trigger upload
#define UPLOAD_WIFI_TIMEOUT_SEC  30     // seconds to wait for Wi-Fi connection

// --- Display ---
#define DISPLAY_WIDTH    320
#define DISPLAY_HEIGHT   480
#define BACKLIGHT_MAX    200  // 0-255 PWM duty cycle

// --- Firmware version ---
#define FIRMWARE_VERSION "1.0.0"

// ── OTA Update Settings ──────────────────────────────────────────────────────
#define OTA_HOSTNAME        "solar-telemetry"   // mDNS hostname: solar-telemetry.local
#define OTA_PASSWORD        "changeme123"        // CHANGE THIS before first flash!
#define OTA_PORT            3232
// How long to stay OTA-ready after uploading trip logs (seconds).
// Arduino IDE / PlatformIO must start upload within this window.
#define OTA_WINDOW_SEC      120
