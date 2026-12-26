# Hardware Context — Verified Purchased Components

> **This document records the exact hardware purchased for the Solar Car Telemetry project.**
> All firmware, enclosure, and sourcing documents reference these verified specs.

---

## A. Display/MCU: Waveshare ESP32-S3-Touch-LCD-3.5

- **ASIN:** B0F3WS2W5R
- **MCU:** ESP32-S3R8, dual-core LX7 @ 240 MHz, 16 MB Flash, 8 MB Octal PSRAM, Wi-Fi + BT5 LE
- **Display:** 3.5" IPS, 320×480, 262K colors
- **Board revision note:** "3.5" uses ST7796 (SPI) + FT6336 touch (I2C); "3.5B" uses AXS15231B (QSPI). Check PCB silkscreen.
- **Onboard I2C bus:** SDA = GPIO 8, SCL = GPIO 7
- **Onboard I2C devices (all on same bus):**
  - **AXP2101 PMIC:** 0x34 — manages power rails, battery telemetry, charging
  - **TCA9554 I/O Expander:** 0x20 — controls LCD reset (EXIO1). **MUST initialize TCA9554 before LCD or screen stays in reset**
  - **QMI8658 6-axis IMU:** 0x6B — onboard, superseded by external BNO085
  - **PCF85063 RTC:** 0x51 — real-time clock with backup battery header
  - **ES8311 Audio Codec:** 0x18 + mic + 6Ω 1W speaker
- **Backlight PWM:** GPIO 6
- **MicroSD card slot:** onboard, SPI interface
- **Expansion header J8 (32-pin):** exposes 3V3, GND, BAT, 5V, GPIO 7/8 (I2C), GPIO 43/44 (UART0), spare GPIOs: GPIO 17, 18, 21, 38–42, 45–48 (camera-shared, usable if no camera attached)

---

## B. IMU: EC Buying BNO080/BNO085

- **ASIN:** B0CDGZMLPP
- **Sensor:** Bosch BNO085 (or BNO080) 9-DoF SiP
- **Use onboard fusion reports:** SH2_LINEAR_ACCELERATION (50–100 Hz) and SH2_ROTATION_VECTOR — gravity already subtracted regardless of mount angle
- **VCC:** 3.3V (from J8 header 3V3 pin)
- **Interface:** I2C, up to 400 kHz
- **I2C Address:** 0x4B default (0x4A if ADDR/ADO pulled low)
- **Does NOT conflict** with any Waveshare onboard devices (0x18, 0x20, 0x34, 0x51, 0x6B)
- **SDA →** GPIO 8, **SCL →** GPIO 7
- **INT →** GPIO 17 (RTC-capable, wake-on-motion from deep sleep)
- **RST →** GPIO 21
- **Library:** Adafruit_BNO08x (SparkFun BNO080 library also works)

---

## C. OBD-II Adapter: Veepeak OBDCheck BLE

- **ASIN:** B073XKQQQW
- **Protocol:** BLE 4.0 ELM327-compatible, auto-sleeps when vehicle off
- **BLE GATT Profile (NimBLE-Arduino client):**
  - Service UUID: `0000fff0-0000-1000-8000-00805f9b34fb` (short `0xFFF0`)
  - Notify/Read Characteristic RX: `0000fff1-0000-1000-8000-00805f9b34fb` (`0xFFF1`)
  - Write Characteristic TX: `0000fff2-0000-1000-8000-00805f9b34fb` (`0xFFF2`)
- **AT Init sequence** (ASCII, terminated with `\r`): `ATZ\r` → `ATE0\r` → `ATL0\r` → `ATS0\r` → `ATSP0\r`
- **Speed poll:** `010D1\r` (trailing `1` forces immediate return after 1 ECU response, avoids 200 ms timeout)
- **Parse:** response `"410DXX"` → `speed_kmh = strtol("XX", NULL, 16)`; `speed_mph = speed_kmh * 0.621371f`
- **2023 Hyundai Tucson:** ⚠️ Do NOT use RPM (`010C`) for driving detection — EV-mode coasting sets RPM=0. Use `010D` speed + BNO085 motion only.
- **2015 Subaru Legacy:** Standard 500 kbps CAN (ISO 15765-4), handles 10–15 Hz `010D1` polling cleanly.

---

## D. Battery: 3.2V 1500mAh LiFePO4 (2-Pack)

- **ASIN:** B0F487TTDY
- **Chemistry:** LiFePO4, 3.2V nominal, 3.65V max charge, 2.5V cutoff, 1500mAh per cell

> ⚠️ **CRITICAL SAFETY WARNING — READ BEFORE CONNECTING:**
> The Waveshare board's AXP2101 PMIC defaults to **4.2V Li-Ion charging**.
> **DO NOT plug the LiFePO4 cell directly into the BAT/J7 connector** — it will overcharge
> and damage the cell (max is 3.65V).
>
> **Safe integration — TP5000 handles charging, AXP2101 provides power only:**
> ```
> Solar Panel → 1N5819 diode → TP5000 (3.6V mode, 500mA) → LiFePO4 cell → MX1.25 → AXP2101
> ```
> AXP2101 charging **must** be disabled in firmware (register 0x18, CHG_EN bit) every boot.
> The TP5000 manages the full 3.6V charge cycle; AXP2101 only regulates power to ESP32-S3.

---

## E. Solar Panel: ShillehTek 6V 3W (110×162mm)

- **Vmp:** 6.0V DC | **Voc:** ~7.2V (direct sun) | **Imp:** 500mA | **Pmax:** 3W
- **Footprint:** 110mm × 162mm rigid epoxy encapsulated panel
- **Expected windshield current:** 200–350mA peak (attenuated by tinted automotive glass)
- Terminate bare wire leads with **JST-PH 2.0mm 2-pin connector** + strain relief
- Add **1N5819 Schottky diode** in series on positive lead before TP5000 `IN+`

> ⚠️ **DO NOT connect panel directly to Waveshare USB-C, VBUS, or BAT** — Voc 7.2V exceeds 5V USB rating

---

## F. Solar Battery Charger: Comimark TP5000 (ASIN: B07XM7WT5M) ✅ PURCHASED

- **Input:** 4.5–9.0V DC (handles 7.2V Voc directly — no pre-regulation needed)
- **Topology:** Switching buck (more efficient and cooler than linear chargers)
- **Termination:** 3.6V ±1% LiFePO4 mode (bridge `3.6V/4.2V` jumper) or 4.2V Li-Ion
- **Default current:** 1.0A → **swap R100 (0.1Ω) → R200 (0.2Ω) for 500mA** to match panel
- **PCB:** 21.5mm × 14.5mm × 4.2mm | Bi-color status LED onboard

> ⚠️ **Three required steps before connecting battery:**
> 1. Bridge `3.6V/4.2V` jumper → verify `BAT+` reads **3.6V** with 5–6V applied to `IN+`, no cell connected
> 2. Swap `R100` (0.1Ω) → `R200` (0.2Ω) on PCB for 500mA charge current
> 3. Add 1N5819 Schottky diode in series on solar `+` lead → `IN+`

**Firmware requirement:** `axp2101_disable_charge()` must run at every boot (`board_init.cpp` step 3).

---

## Software Stack

- **Framework:** Arduino-ESP32 v3.x or ESP-IDF with FreeRTOS
- **Libraries:** lvgl v8.3+/v9.x, LovyanGFX or Waveshare esp_lcd BSP (with TCA9554 handling), NimBLE-Arduino, Adafruit_BNO08x, ArduinoJson + HTTPClient + LittleFS/SD
- **State machine states:** `STATE_SLEEP`, `STATE_DRIVING`, `STATE_PARKED_UPLOAD`
  - `STATE_SLEEP`: GPIO 6 LOW (backlight off), AXP2101 display rails disabled, BLE off, deep sleep, wake on BNO085 INT (GPIO 17, ext0/ext1 RTC GPIO)
  - `STATE_DRIVING`: Core 0: OBD-II `010D1` @ 10–15 Hz + BNO085 LINEAR_ACCELERATION @ 50–100 Hz; Core 1: LVGL + PSRAM ring buffer → LittleFS/SD
  - `STATE_PARKED_UPLOAD`: triggered when speed==0 and IMU accel < 0.15 m/s² for 120 seconds; disconnects BLE, turns off LCD backlight, connects Wi-Fi, POST queued trip files, deletes uploaded logs, → `STATE_SLEEP`

---

## GPIO Summary

| GPIO | Function | Notes |
|------|----------|-------|
| 6 | Backlight PWM | LOW = off; HIGH/PWM = on |
| 7 | SCL (I2C) | Shared: onboard + BNO085 |
| 8 | SDA (I2C) | Shared: onboard + BNO085 |
| 17 | BNO085 INT | RTC-capable; ext0/ext1 wake from deep sleep |
| 21 | BNO085 RST | Active-low reset |
| 43 | UART0 TX | Expansion header J8 |
| 44 | UART0 RX | Expansion header J8 |

## I2C Device Map (GPIO 7/8 bus)

| Address | Device | Role |
|---------|--------|------|
| 0x18 | ES8311 | Audio codec (not used for telemetry) |
| 0x20 | TCA9554 | I/O expander — **init FIRST; controls LCD reset** |
| 0x34 | AXP2101 | PMIC — power management, battery telemetry |
| 0x4B | BNO085 | External IMU — primary motion sensor |
| 0x51 | PCF85063 | RTC — real-time clock |
| 0x6B | QMI8658 | Onboard IMU — **present but unused** (superseded by BNO085) |
