# Firmware Architecture — Solar Car Telemetry Display

## 1. High-Level System Design

### Hardware Platform
- **MCU Board:** Waveshare ESP32-S3-Touch-LCD-3.5 (ASIN: B0F3WS2W5R)
  - ESP32-S3R8, dual-core LX7 @ 240 MHz, 16 MB Flash, 8 MB Octal PSRAM
  - Display: 3.5" IPS, 320×480, ST7796 (SPI) + FT6336 touch (I2C)
  - Backlight PWM: **GPIO 6**
  - Onboard I2C bus: **SDA = GPIO 8, SCL = GPIO 7**
- **IMU:** EC Buying BNO085 (ASIN: B0CDGZMLPP) — INT → **GPIO 17**, RST → **GPIO 21**
- **OBD-II:** Veepeak OBDCheck BLE (ASIN: B073XKQQQW) — BLE GATT (service `0xFFF0`)
- **Battery:** LiFePO4 3.2V 1500mAh 2-pack (ASIN: B0F487TTDY) — see **critical warning** in §4.5

> ⚠️ **CRITICAL — BOARD BOOT SEQUENCE:**
> The TCA9554 I/O expander (0x20) controls the LCD reset line (EXIO1).
> **You MUST initialize TCA9554 before initializing the LCD driver** or the screen stays
> in reset and will not display anything.

### Onboard I2C Device Map (GPIO 7/8 bus)

| Address | Device | Role |
|---------|--------|------|
| 0x18 | ES8311 | Audio codec + mic (not used for telemetry) |
| 0x20 | TCA9554 | I/O expander — **init FIRST; controls LCD reset** |
| 0x34 | AXP2101 | PMIC — power rails, battery telemetry, charging |
| 0x4B | BNO085 | External IMU — primary motion sensor |
| 0x51 | PCF85063 | RTC — real-time clock with backup battery header |
| 0x6B | QMI8658 | Onboard IMU — **present but unused** (superseded by BNO085) |

### Core Responsibilities
**Core 0 (Sensor & BLE):**
- BNO085 `SH2_LINEAR_ACCELERATION` reports at 50–100 Hz via hardware INT (GPIO 17)
- OBD-II polling via BLE at 10–15 Hz
- Motion detection and wake logic
- Circular buffer ringlog writing to Flash/SD

**Core 1 (UI & Storage):**
- LVGL Tileview rendering at 30 FPS
- LittleFS / microSD buffered writes
- Trip state machine (STATE_SLEEP → STATE_DRIVING → STATE_PARKED_UPLOAD)
- Wi-Fi connection and HTTP POST to Home Assistant

---

## 2. Power & Sleep States

### **STATE_SLEEP** (Parked, No Motion)
- **ESP32-S3:** Deep sleep (~10–20 µA)
- **Display:** Off — GPIO 6 LOW (backlight PWM disabled); AXP2101 display rails disabled
- **IMU:** BNO085 operational; hardware INT wired to RTC GPIO 17 (ext0/ext1 wake)
- **OBD-II:** BLE disconnected
- **Wake trigger:** BNO085 INT on GPIO 17 fires on motion

### **STATE_DRIVING** (Driving)
- **ESP32-S3:** Both cores running
- **Core 0:** BNO085 `SH2_LINEAR_ACCELERATION` @ 50–100 Hz + OBD-II `010D1` @ 10–15 Hz
- **Core 1:** 30 FPS LVGL redraw + PSRAM ring buffer → LittleFS/SD writes
- **Display:** Full brightness — GPIO 6 PWM active; AXP2101 display rails enabled
- **OBD-II:** BLE connected and streaming speed
- **Trigger:** BNO085 INT wakes from STATE_SLEEP; speed > 0 or linear accel > threshold

### **STATE_PARKED_UPLOAD** (Parked, Uploading)
- **Trigger:** speed == 0 AND BNO085 linear accel < 0.15 m/s² for 120 seconds
- **Actions:** Disconnect BLE → turn off LCD backlight (GPIO 6 LOW) → connect Wi-Fi → POST queued trip files → delete uploaded logs → enter STATE_SLEEP

### **Battery Charging**
- **⚠️ WARNING:** AXP2101 PMIC defaults to **4.2V Li-Ion charging** — do **NOT** connect
  the LiFePO4 cell to the BAT/J7 connector. See §4.5 for safe integration.
- CN3058 LiFePO4 solar charger (3.6V termination) charges externally
- AXP2101 battery telemetry read via I2C (0x34) for state-of-charge display

---

## 3. State Machine (Pseudo-Code)

```
GLOBAL STATE: STATE_SLEEP, STATE_DRIVING, STATE_PARKED_UPLOAD

#define PARKED_THRESHOLD_SEC   120    // 2 minutes
#define PARKED_ACCEL_MAX_MS2   0.15f  // m/s²

uint32_t parked_timer_sec = 0;

void main_loop_core0() {
  // High-priority sensor I/O
  while (1) {
    // Read BNO085 SH2_LINEAR_ACCELERATION (gravity already subtracted)
    imu_read_linear_accel();  // INT-driven on GPIO 17

    // If STATE == STATE_DRIVING: poll OBD-II speed at 10–15 Hz
    if (state == STATE_DRIVING) {
      ble_obd2_write("010D1\r");   // 010D + trailing 1 = immediate response
      // Parse response: "410DXX" → speed_kmh = strtol("XX", NULL, 16)
    }

    // Detect parked condition
    float lin_accel_mag = sqrt(ax² + ay² + az²);
    if (speed_kmh == 0 && lin_accel_mag < PARKED_ACCEL_MAX_MS2) {
      parked_timer_sec++;
      if (parked_timer_sec >= PARKED_THRESHOLD_SEC && state == STATE_DRIVING) {
        state = STATE_PARKED_UPLOAD;
      }
    } else {
      parked_timer_sec = 0;
      if (state == STATE_SLEEP) {
        state = STATE_DRIVING;
        axp2101_enable_display_rails();
        gpio_set_level(GPIO_BACKLIGHT, 1);  // GPIO 6 HIGH
      }
    }

    // Ring-log write every 100 ms (non-blocking)
    ringlog_write_sample(timestamp, speed, ax, ay, az, battery_v);
  }
}

void main_loop_core1() {
  // UI & high-level state management
  while (1) {
    // Render LVGL Tileview (30 FPS = 33 ms per frame)
    lv_task_handler();

    if (state == STATE_PARKED_UPLOAD) {
      ring_log_finalize_trip();      // Seal current trip file
      ble_disconnect();
      gpio_set_level(GPIO_BACKLIGHT, 0);  // GPIO 6 LOW
      wifi_connect_home_network();
      http_post_logs_to_homeassistant();
      ring_log_delete_uploaded();
      axp2101_disable_display_rails();
      state = STATE_SLEEP;
      esp_deep_sleep_enable_ext0_wakeup(GPIO_NUM_17, 1);  // BNO085 INT
      esp_deep_sleep_start();
    }

    // Handle touchscreen input (FT6336 via I2C)
    handle_lvgl_input();

    // Periodic battery state-of-charge read from AXP2101 via I2C (0x34)
    static uint32_t battery_read_ticks = 0;
    if (battery_read_ticks++ % 30 == 0) {  // 30 × 33ms ≈ 1 sec
      battery_percent = axp2101_read_battery_percent();
    }
  }
}
```

---

## 4. Firmware Components

### **4.1 IMU Driver (BNO085)**
**File:** `src/imu_driver.c`
- **Device:** EC Buying BNO085 (ASIN: B0CDGZMLPP) — Bosch BNO085 9-DoF SiP
- **I2C address:** 0x4B (default; 0x4A if ADDR/ADO pulled low)
- **I2C bus:** GPIO 8 (SDA), GPIO 7 (SCL) — shared with onboard Waveshare devices
- **INT pin:** GPIO 17 — RTC-capable; used for ext0/ext1 wake from deep sleep
- **RST pin:** GPIO 21 — active-low reset
- **Library:** `Adafruit_BNO08x` (or SparkFun BNO080 library)
- **Function:** `imu_init()` — Enable `SH2_LINEAR_ACCELERATION` @ 50–100 Hz + `SH2_ROTATION_VECTOR`; gravity is **already subtracted by onboard fusion regardless of mount angle**
- **Function:** `imu_read_linear_accel()` — Read X, Y, Z (m/s²) from SH2 report
- **Wake:** `esp_deep_sleep_enable_ext0_wakeup(GPIO_NUM_17, 1)` — fires on BNO085 INT
- **Output:** Global `imu_data_t` struct (timestamp, ax, ay, az)

```c
typedef struct {
  uint32_t timestamp_ms;
  float lin_accel_x, lin_accel_y, lin_accel_z;  // m/s² (gravity subtracted)
} imu_data_t;
```

**Note:** The Waveshare board also has an onboard QMI8658 (I2C 0x6B) but it is **not used**; BNO085 provides superior 9-DoF fusion with hardware gravity compensation.

### **4.2 OBD-II BLE Polling (NimBLE-Arduino)**
**File:** `src/ble_obd2.c`
- **Device:** Veepeak OBDCheck BLE (ASIN: B073XKQQQW) — BLE 4.0 ELM327-compatible
- **GATT Service UUID:** `0000fff0-0000-1000-8000-00805f9b34fb` (`0xFFF0`)
- **Write Characteristic TX:** `0000fff2-0000-1000-8000-00805f9b34fb` (`0xFFF2`)
- **Notify/Read Characteristic RX:** `0000fff1-0000-1000-8000-00805f9b34fb` (`0xFFF1`)
- **Function:** `ble_obd2_init()` — Scan for Veepeak; subscribe to `0xFFF1` notifications; store MAC in NVS
- **AT Init sequence** (each terminated with `\r`): `ATZ` → `ATE0` → `ATL0` → `ATS0` → `ATSP0`
- **Function:** `ble_obd2_poll_speed()` — Write `010D1\r` to `0xFFF2`; parse notify response
- **Parse:** `"410DXX"` → `speed_kmh = strtol("XX", NULL, 16)`; `speed_mph = speed_kmh * 0.621371f`
- **Fallback:** If BLE disconnects for >5 sec, infer driving state from BNO085 linear accel only
- **⚠️ 2023 Tucson note:** Do **NOT** use RPM (`010C`) for driving detection — EV-mode coasting sets RPM=0. Use speed (`010D`) + BNO085 motion only.
- **Output:** Global `speed_kmh` and `speed_valid` flag

```c
typedef struct {
  uint8_t mac[6];
  uint16_t speed_kmh;
  uint32_t last_update_ms;
  bool is_connected;
} ble_obd2_state_t;
```

### **4.3 Backlight & AXP2101 Power Control**
**File:** `src/power_control.c`
- **Backlight PWM:** GPIO 6 — `gpio_set_level(GPIO_NUM_6, 1)` = on; `0` = off
- **AXP2101 PMIC:** I2C address 0x34 — manages display power rails, battery telemetry
- **Function:** `axp2101_enable_display_rails()` — write AXP2101 registers over I2C to power LCD
- **Function:** `axp2101_disable_display_rails()` — disable LCD rails (reduces sleep current)
- **Function:** `axp2101_read_battery_percent()` — read state-of-charge from AXP2101 register
- **Note:** No external MOSFET needed; AXP2101 handles display power gating internally

### **4.4 Ring Log (Circular Flash Storage)**
**File:** `src/ringlog.c`
- **Layout:** LittleFS partition (1 MB = 1024 sectors × 1024 bytes) or microSD (onboard SPI slot)
- **Ring Buffer:** Preallocated 1024-sector log file; write pointer wraps on overflow
- **Sample Size:** 32 bytes (uint32_t timestamp + 3 × float accel + uint16_t speed + uint8_t battery%)
- **Write Rate:** ~3.2 KB/s at 100 samples/sec → ~300 seconds (5 min) per 1 MB before wrap
- **PSRAM:** 8 MB Octal PSRAM used as in-memory ring buffer before flush to storage

```c
typedef struct {
  uint32_t timestamp_ms;      // 4 bytes
  int16_t accel[3];           // 6 bytes (quantized to 0.01 m/s², gravity-compensated)
  int16_t gyro[3];            // 6 bytes (quantized to 0.1 rad/s)
  int16_t mag[3];             // 6 bytes (quantized to 1 µT)
  uint16_t speed_kmh;         // 2 bytes
  uint8_t battery_pct;        // 1 byte
  uint8_t flags;              // 1 byte (trip_id, reserved)
} __attribute__((packed)) ringlog_sample_t;  // 32 bytes total
```

**Trip Files:**
- File format: `trips/YYYYMMDD_HHMMSS_<vehicle>.trip`
- Header (128 bytes): start time (from PCF85063 RTC at 0x51), vehicle ID, OBD-II MAC
- Body: N × ringlog_sample_t
- Finalize on: speed == 0 AND linear accel < 0.15 m/s² for 120 seconds (STATE_PARKED_UPLOAD trigger)

### **4.5 Battery Management (AXP2101 + CN3058)**
**File:** `src/battery.c`

> ⚠️ **CRITICAL SAFETY WARNING:**
> The Waveshare board's AXP2101 PMIC (I2C 0x34) defaults to **4.2V Li-Ion charging voltage**.
> **DO NOT plug the LiFePO4 cell (max 3.65V) into the BAT/J7 connector** — this will
> overcharge and permanently damage the cell.
>
> **Safe integration options:**
> 1. External CN3058 LiFePO4 charger (3.6V cutoff) → 3.2V→5V boost → Waveshare 5V/VBUS pin
> 2. Regulated 3.3V buck-boost from CN3058/LiFePO4 → Waveshare 3V3 pin (BAT disconnected)

- **State-of-charge:** Read via AXP2101 I2C register (address 0x34) — no raw ADC needed
- **Sampling:** Every 1 sec in Core 1
- **LiFePO4 voltage map:** 3.5V → 100%; 2.5V → 0% cutoff (linear; do not use logarithmic)
- **Deep sleep alert:** If battery < 5%, enter STATE_SLEEP immediately and don't wake until charged

```c
uint8_t battery_percent_from_voltage(float vbat_v) {
  if (vbat_v >= 3.5) return 100;
  if (vbat_v <= 2.5) return 0;
  return (uint8_t)((vbat_v - 2.5) / (3.5 - 2.5) * 100);
}
```

### **4.6 LVGL UI (Tileview & Views)**
**File:** `src/ui_views.c`
**Tile Layout:**
```
[ Speed Gauge | Accel Graph | Trip Logs | Status ]
   (0,0)        (1,0)         (2,0)      (3,0)
```

**Tile 0 — Speed Gauge & Live G-Force:**
- Central numeric speed display (font size 48)
- Smaller "max acceleration" badge below
- 3-axis G-force arc gauges around perimeter (optional for round display)
- Real-time update every 100 ms

**Tile 1 — Multi-Axis Time-Series Graph:**
- 3-line chart: accel_x (red), accel_y (green), accel_z (blue) vs. time
- X-axis: last 30 seconds (scrolling window)
- Y-axis: ±2G auto-scale
- Tap to freeze graph; long-press to export snapshot

**Tile 2 — Trip Summary & Logs:**
- List of past trips (sortable by date/max_G/duration)
- Each row: `2024-12-25 14:32 | 5m 32s | 0.95G max | 2023 Tucson`
- Swipe-to-delete for cleanup

**Tile 3 — Status & Settings:**
- Battery %: `94%` (charging icon if Vbat rising)
- OBD-II: `Connected (Tucson)` or `No Signal`
- Storage: `12 trips | 456 KB used`
- **Button:** "Upload Logs Now" → force Wi-Fi + POST immediately
- **Button:** "Settings" → vehicle selection, graph sensitivity, screen timeout

**Controls:**
- **Swipe left/right:** Cycle tiles
- **Single tap:** Toggle graph freeze / overlay sub-view
- **Long press (1.5 sec):** Open Status tile
- **Swipe down:** Blank screen (logging continues)

### **4.7 Wi-Fi & HTTP Upload (esp_http_client)**
**File:** `src/homeassistant_uploader.c`
- **Connection:** Use `esp_wifi_set_ps(WIFI_PS_MODEM)` for low-power Wi-Fi scanning
- **Network:** Stored SSID + PSK in NVS (configured once at first boot)
- **Endpoint:** Home Assistant webhook or RESTful sensor at `http://homeassistant.local:8123/api/webhook/<webhook_id>`
- **Payload (JSON):** Compress trip file into JSON array

```json
{
  "vehicle": "2023_Tucson",
  "obd2_mac": "AA:BB:CC:DD:EE:FF",
  "trip_start": "2024-12-25T14:32:00Z",
  "trip_end": "2024-12-25T14:37:32Z",
  "duration_sec": 332,
  "sample_count": 3320,
  "max_accel_g": 0.95,
  "distance_km": 2.4,
  "samples": [
    {"ts": 0, "speed_kmh": 0, "ax": 0.05, "ay": 0.02, "az": 0.98},
    {"ts": 100, "speed_kmh": 15, "ax": 0.12, "ay": 0.08, "az": 0.97},
    ...
  ]
}
```

**Retry Logic:**
- POST with 5-second timeout
- If 5xx or timeout, enqueue for retry (max 3 retries over 24 hours)
- After successful upload, delete `.trip` file and log event to Home Assistant

---

## 5. Boot & Initialization Sequence

```
1. esp_sleep_get_wakeup_cause()
   ├─ EXT0/EXT1 (BNO085 INT on GPIO 17) → STATE_DRIVING
   └─ Power-on reset → Check AXP2101 battery SOC; if < 2%, hold in STATE_SLEEP

2. i2c_init(SDA=GPIO_8, SCL=GPIO_7, freq=400000)

3. tca9554_init()                   ← MUST be FIRST; releases LCD reset line (EXIO1)

4. axp2101_init()                   ← Configure power rails via I2C (0x34)

5. lcd_init()                       ← ST7796 via SPI; now safe after TCA9554 init
   - gpio_set_level(GPIO_NUM_6, 1)  ← Backlight on (GPIO 6 PWM)
   
6. ft6336_touch_init()              ← Touch via I2C (same bus)

7. bno085_init(I2C_ADDR_0x4B)
   - Enable SH2_LINEAR_ACCELERATION @ 100 Hz
   - Enable SH2_ROTATION_VECTOR @ 50 Hz
   - Configure INT on GPIO 17 (active-high)
   - RST available on GPIO 21
   
8. ble_obd2_init()
   - Load MAC from NVS; start BLE scan for 10 sec
   - Connect to Veepeak (service 0xFFF0); subscribe to 0xFFF1 notifications
   - Send AT init: ATZ\r → ATE0\r → ATL0\r → ATS0\r → ATSP0\r
   
9. ringlog_init()
   - Open or create current trip file in LittleFS
   - PCF85063 RTC (I2C 0x51) provides timestamps
   
10. lvgl_init()
    - Load display driver (LovyanGFX or Waveshare esp_lcd BSP)

11. wifi_credentials_check()
    - If not stored in NVS, block until configured

12. xTaskCreatePinnedToCore(sensor_task, "sensor", 8192, NULL, 20, NULL, 0);  // Core 0
    xTaskCreatePinnedToCore(ui_task, "ui", 8192, NULL, 15, NULL, 1);           // Core 1
```

---

## 6. Wireless Protocols

### **BLE (OBD-II Polling)**
- **Device:** Veepeak OBDCheck BLE (ASIN: B073XKQQQW) — BLE 4.0, auto-sleeps when vehicle off
- **Service UUID:** `0000fff0-0000-1000-8000-00805f9b34fb` (`0xFFF0`)
- **Write TX UUID:** `0000fff2-0000-1000-8000-00805f9b34fb` (`0xFFF2`)
- **Notify RX UUID:** `0000fff1-0000-1000-8000-00805f9b34fb` (`0xFFF1`)
- **MTU:** Negotiate 256 bytes; fallback to 23 bytes (BLE default)
- **AT Init sequence** (write to `0xFFF2`, each terminated with `\r`):
  ```
  ATZ\r      ← Reset adapter
  ATE0\r     ← Echo off
  ATL0\r     ← Line feeds off
  ATS0\r     ← Spaces off
  ATSP0\r    ← Auto-detect OBD-II protocol
  ```
- **Speed poll** (write `010D1\r` to `0xFFF2`):
  ```
  010D1\r                     ← PID 010D + trailing "1" = immediate response (no 200ms timeout)
  ```
- **Response parse** (received on `0xFFF1` notification):
  ```
  410DXX                      ← Header 41 0D + data byte XX
  speed_kmh = strtol("XX", NULL, 16)
  speed_mph = speed_kmh * 0.621371f
  ```
- **⚠️ 2023 Tucson:** Do **NOT** use `010C` (RPM) for driving detection — EV-mode coasting sets RPM=0. Use `010D` speed + BNO085 `SH2_LINEAR_ACCELERATION` only.
- **2015 Legacy:** Standard 500 kbps CAN (ISO 15765-4); handles 10–15 Hz `010D1` polling cleanly.

### **Wi-Fi (Home Assistant Upload)**
- **Mode:** Station (STA) only; no softAP
- **Connection:** WPA2-PSK to home SSID stored in NVS
- **Power Save:** Modem sleep; active only during STATE_PARKED_UPLOAD
- **Timeout:** 10 sec to connect; if fail, skip upload and retry in 24 hours

---

## 7. Error Handling & Fallbacks

| Error | Detection | Fallback |
|-------|-----------|----------|
| **IMU Offline** | No I2C ACK at 0x4B for 5 sec | Log warning, infer motion from speed changes only |
| **OBD-II Disconnected** | No BLE packet for 10 sec | Use BNO085 linear accel as proxy; show "🔗 ?" in UI |
| **Battery Critical** | AXP2101 SOC < 5% | Log final sample, halt logging, deep sleep |
| **Wi-Fi Upload Failed** | No HTTP 200 after 3 retries | Enqueue trip file for retry in 24 hours; don't delete local copy |
| **Storage Full** | LittleFS write fails | Halt new logging; erase oldest trips; alert via screen |
| **TCA9554 Init Fail** | No I2C ACK at 0x20 | LCD will stay in reset — halt with error message on serial |
| **BNO085 INT stuck** | GPIO 17 never fires | Fall back to I2C polling at 50 Hz; disable ext0 wake |

---

## 8. Compile & Flash

**Build System:** Arduino-ESP32 v3.x or ESP-IDF v5.1+ with CMake
```bash
# Arduino-ESP32 v3.x (recommended)
# Board: "ESP32S3 Dev Module"
# PSRAM: "OPI PSRAM" (8 MB Octal)
# Flash: 16 MB
# Partition: custom (allocate LittleFS: 1 MB at offset 0x2F0000)

# Or ESP-IDF:
idf.py set-target esp32s3
idf.py menuconfig
  # Enable SPIRAM (OPI mode for 8 MB Octal PSRAM)
  # Enable BLE + Wi-Fi
idf.py build && idf.py -p /dev/ttyUSB0 flash monitor
```

**Core Libraries:**
- **NimBLE-Arduino** — BLE client for Veepeak OBDCheck BLE
- **Adafruit_BNO08x** — BNO085 SH2 fusion reports (SH2_LINEAR_ACCELERATION, SH2_ROTATION_VECTOR)
- **lvgl v8.3+/v9.x** — UI framework
- **LovyanGFX** or Waveshare `esp_lcd` BSP — display driver (includes TCA9554 handling)
- **ArduinoJson** — trip file serialization
- **HTTPClient** — Wi-Fi upload to Home Assistant
- **LittleFS** or SD — trip storage (onboard SPI microSD slot)

---

## 9. Testing Checklist

- [ ] I2C scan at boot: confirm ACKs at 0x18, 0x20, 0x34, 0x4B, 0x51 (and 0x6B for onboard QMI8658)
- [ ] TCA9554 (0x20) init before LCD — verify screen lights up; if blank, TCA9554 not releasing reset
- [ ] BNO085 at 0x4B: gravity-compensated linear accel reads ~0 m/s² when stationary (not ~9.8)
- [ ] BNO085 INT on GPIO 17 fires when board is tilted/moved
- [ ] Deep sleep wake: IMU motion → GPIO 17 ext0 → board wakes, enters STATE_DRIVING
- [ ] Backlight GPIO 6: set LOW = off, HIGH/PWM = on (measured with multimeter)
- [ ] AXP2101 (0x34): state-of-charge reads reasonable battery % on startup
- [ ] OBD-II: Veepeak (ASIN B073XKQQQW) connects via BLE GATT service 0xFFF0
- [ ] AT init sequence completes (ATZ, ATE0, ATL0, ATS0, ATSP0 each with \r)
- [ ] 010D1\r response parses correctly to speed_kmh
- [ ] ⚠️ **Tucson only:** verify driving detection uses speed (010D) + accel, NOT RPM (010C)
- [ ] STATE_PARKED_UPLOAD triggers after 120 s at speed==0 + accel < 0.15 m/s²
- [ ] Wi-Fi connects and POST succeeds → trip file deleted; STATE_SLEEP entered
- [ ] Deep sleep draw: measure total current (target < 20 µA)
