// =============================================================================
// board_init.cpp — Hardware initialization implementation
// =============================================================================

#include "board_init.h"

LGFX display;

// ---------------------------------------------------------------------------
// Internal helpers
// ---------------------------------------------------------------------------

bool i2c_write_reg(uint8_t addr, uint8_t reg, uint8_t val) {
    Wire.beginTransmission(addr);
    Wire.write(reg);
    Wire.write(val);
    return Wire.endTransmission() == 0;
}

uint8_t i2c_read_reg(uint8_t addr, uint8_t reg) {
    Wire.beginTransmission(addr);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom((uint8_t)addr, (uint8_t)1);
    return Wire.available() ? Wire.read() : 0xFF;
}

// ---------------------------------------------------------------------------
// Step 1: I2C bus scan (diagnostic)
// ---------------------------------------------------------------------------
static void i2c_scan() {
    Serial.println("[I2C] Bus scan:");
    int found = 0;
    for (uint8_t addr = 0x08; addr < 0x78; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.printf("[I2C]   Found device at 0x%02X\n", addr);
            found++;
        }
    }
    if (found == 0) Serial.println("[I2C]   No devices found");
    else Serial.printf("[I2C]   %d device(s) found\n", found);
}

// ---------------------------------------------------------------------------
// Step 2: TCA9554 — MUST run before LCD init (holds LCD in reset via EXIO1)
//
// TCA9554 register map:
//   0x00 Input port
//   0x01 Output port
//   0x02 Polarity inversion
//   0x03 Configuration (0=output, 1=input) — default is all inputs (0xFF)
//
// EXIO1 = bit 1 of the output port → controls LCD RST
// ---------------------------------------------------------------------------
static bool tca9554_init() {
    // Verify device is present
    Wire.beginTransmission(ADDR_TCA9554);
    if (Wire.endTransmission() != 0) {
        Serial.println("[TCA9554] ERROR: device not found at 0x20!");
        return false;
    }

    // Set all pins as outputs (config register 0x03 = 0x00)
    if (!i2c_write_reg(ADDR_TCA9554, 0x03, 0x00)) {
        Serial.println("[TCA9554] ERROR: failed to configure as outputs");
        return false;
    }

    // Drive all outputs high initially (safe default)
    if (!i2c_write_reg(ADDR_TCA9554, 0x01, 0xFF)) {
        Serial.println("[TCA9554] ERROR: failed to set outputs high");
        return false;
    }

    // Pulse LCD reset LOW then HIGH via EXIO1 (bit 1)
    // Assert reset LOW
    if (!i2c_write_reg(ADDR_TCA9554, 0x01, 0xFD)) { // bit 1 = 0
        Serial.println("[TCA9554] ERROR: failed to assert LCD reset");
        return false;
    }
    delay(20);

    // Release reset HIGH
    if (!i2c_write_reg(ADDR_TCA9554, 0x01, 0xFF)) { // bit 1 = 1
        Serial.println("[TCA9554] ERROR: failed to release LCD reset");
        return false;
    }
    delay(120); // Allow LCD controller to boot

    Serial.println("[TCA9554] Init OK — LCD reset pulsed via EXIO1");
    return true;
}

// ---------------------------------------------------------------------------
// Step 3: AXP2101 — Disable battery charging (TP5000 handles LiFePO4 charging)
//
// POWER ARCHITECTURE:
//   ShillehTek 6V/3W solar panel (Voc ~7.2V)
//     → 1N5819 Schottky diode (reverse-leakage protection)
//     → TP5000 IN+ (switching buck, 3.6V LiFePO4 mode, 500mA)
//     → LiFePO4 18650 (BAT+ / BAT-)
//     → Waveshare MX1.25 battery connector
//     → AXP2101 provides regulated 3.3V/1.8V rails to ESP32-S3
//
// The TP5000 manages the full charge cycle at 3.6V.
// The AXP2101 must NOT also attempt to charge — it defaults to 4.2V Li-Ion
// which would overcharge and damage the 3.65V-max LiFePO4 cell.
//
// AXP2101 register 0x18 (CHG_SET) bit 1 = CHG_EN. Clear it every boot.
// ---------------------------------------------------------------------------
static bool axp2101_init() {
    Wire.beginTransmission(ADDR_AXP2101);
    if (Wire.endTransmission() != 0) {
        Serial.println("[AXP2101] WARNING: device not found at 0x34");
        return false;
    }

    uint8_t chg_set = i2c_read_reg(ADDR_AXP2101, 0x18);
    // Clear CHG_EN bit (bit 1) to disable charging
    chg_set &= ~(1 << 1);
    if (!i2c_write_reg(ADDR_AXP2101, 0x18, chg_set)) {
        Serial.println("[AXP2101] WARNING: failed to disable charging");
        return false;
    }

    Serial.println("[AXP2101] BAT charging DISABLED. TP5000 handles LiFePO4 @ 3.6V.");
    Serial.println("[AXP2101] Path: Solar→1N5819→TP5000→LiFePO4→MX1.25→AXP2101(power only).");
    Serial.println("[AXP2101] SAFETY: CHG_EN cleared. LiFePO4 max 3.65V; AXP2101 would charge to 4.2V.");
    return true;
}

// ---------------------------------------------------------------------------
// Public entry point
// ---------------------------------------------------------------------------
bool board_init() {
    // 1. Initialize I2C bus (shared by all onboard devices)
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
    Wire.setClock(400000);
    Serial.println("[board_init] I2C initialized (SDA=8, SCL=7, 400kHz)");

    // 2. Scan I2C bus for diagnostics
    i2c_scan();

    // 3. TCA9554 — MUST be before LCD init
    if (!tca9554_init()) {
        Serial.println("[board_init] WARNING: TCA9554 init failed — display may not work");
    }

    // 4. AXP2101 — disable charging for LiFePO4 safety
    axp2101_init(); // non-fatal if absent

    // 5. Initialize LovyanGFX display (ST7796 via SPI3)
    Serial.println("[board_init] Initializing display (ST7796)...");
    display.init();
    display.setRotation(0);
    display.fillScreen(TFT_BLACK);
    Serial.println("[board_init] Display OK");

    // 6. Set backlight brightness
    display.setBrightness(BACKLIGHT_MAX);
    Serial.printf("[board_init] Backlight set to %d/255\n", BACKLIGHT_MAX);

    // Show a brief splash to confirm display is working
    display.setTextColor(TFT_WHITE, TFT_BLACK);
    display.setTextSize(2);
    display.setCursor(60, 220);
    display.print("Solar Telemetry");
    display.setCursor(100, 250);
    display.print("v" FIRMWARE_VERSION);

    Serial.println("[board_init] Board initialization complete");
    return true;
}
