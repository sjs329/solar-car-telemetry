# Firmware Architecture — Solar Car Telemetry Display

## 1. High-Level System Design

### Core Responsibilities
**Core 0 (Sensor & BLE):**
- IMU sampling at 50–100 Hz with hardware interrupt (`INT` pin)
- OBD-II polling via BLE at 10–15 Hz
- Motion detection and wake logic
- Circular buffer ringlog writing to Flash

**Core 1 (UI & Storage):**
- LVGL Tileview rendering at 30 FPS
- LittleFS / microSD buffered writes
- Trip state machine (IN_PROGRESS → PARKED → UPLOAD)
- Wi-Fi connection and HTTP POST to Home Assistant

---

## 2. Power & Sleep States

### **IDLE** (Parked, No Motion)
- **ESP32-S3:** Deep sleep (~10–20 µA)
- **Display:** Off (backlight MOSFET gated to 0V)
- **IMU:** Operational with hardware interrupt wired to RTC GPIO
- **OBD-II:** Disconnected
- **Trigger:** IMU motion or wake pin pulls GPIO37 (RTC GPIO)

### **ACTIVE** (Driving)
- **ESP32-S3:** Both cores running
- **Core 0:** 50 Hz IMU + 10 Hz OBD-II polling
- **Core 1:** 30 FPS LVGL redraw + ringlog writes every 100 ms
- **Display:** Full brightness
- **OBD-II:** Connected and streaming speed
- **Trigger:** IMU detects acceleration or speed > 1 m/s

### **UPLOAD** (Parked, Ready for Wi-Fi)
- **ESP32-S3:** Cores active
- **Core 0:** Minimal polling (watchdog only)
- **Core 1:** Wi-Fi scan → connect to home network
- **Transition:** After 2 min no motion + speed = 0

### **CHARGING** (Any State)
- CN3058 solar charger trickles current to 18650 LiFePO4 cell
- Firmware samples ADC on VBAT pin every 10 sec
- If battery crosses 90% threshold, brief haptic/screen notification

---

## 3. State Machine (Pseudo-Code)

```
GLOBAL STATE: IDLE, ACTIVE, UPLOAD

TIMER motion_timeout_timer = 0
TIMER upload_window_timer = 0

void main_loop_core0() {
  // High-priority sensor I/O
  while (1) {
    // Poll IMU INT pin and read 50 Hz
    imu_read_accel_gyro_mag();
    
    // If STATE == ACTIVE:
    //   Poll OBD-II speed every 100 ms (~10 Hz)
    if (state == ACTIVE) {
      ble_obd2_poll_speed(PID_010D);
    }
    
    // Check motion & wake logic
    float accel_magnitude = sqrt(ax² + ay² + az²);
    if (accel_magnitude > MOTION_THRESHOLD) {
      motion_timeout_timer = MOTION_TIMEOUT_SEC;
      if (state == IDLE) {
        state = ACTIVE;
        backlight_mosfet_on();  // Gate high-side P-channel MOSFET
        wdt_pet();              // Feed watchdog
      }
    }
    
    // Decrement motion timeout
    if (motion_timeout_timer > 0) {
      motion_timeout_timer--;
    } else if (state == ACTIVE && speed_kmh == 0) {
      state = PARKED;
      upload_window_timer = UPLOAD_WINDOW_SEC;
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
    
    // If STATE == PARKED and upload_window_timer expired:
    if (state == PARKED && upload_window_timer == 0) {
      state = UPLOAD;
      ring_log_finalize_trip();  // Seal current trip file
      wifi_connect_home_network();
      http_post_logs_to_homeassistant();
      ring_log_archive_uploaded();
      state = IDLE;
      backlight_mosfet_off();  // Gate low-side MOSFET to 0V
      esp_deep_sleep();
    }
    
    // Handle touchscreen input (if awake)
    handle_lvgl_input();
    
    // Periodic battery voltage read (every 1 sec)
    static uint32_t battery_read_ticks = 0;
    if (battery_read_ticks++ % 30 == 0) {  // 30 × 33ms ≈ 1 sec
      battery_percent = adc_read_battery();
    }
  }
}
```

---

## 4. Firmware Components

### **4.1 IMU Driver (BNO085)**
**File:** `src/imu_driver.c`
- **Function:** `imu_init()` — Configure 50 Hz gravity-compensated linear accel + gyro + compass
- **Function:** `imu_read_linear_accel()` — Read X, Y, Z (m/s²) from SHTP report (0xF8)
- **Hardware Interrupt:** GPIO8 wired to `INT` pin; RTC GPIO37 armed for sleep wake
- **Output:** Global `imu_data_t` struct (timestamp, ax, ay, az, gx, gy, gz, mx, my, mz)

```c
typedef struct {
  uint32_t timestamp_ms;
  float lin_accel_x, lin_accel_y, lin_accel_z;  // m/s²
  float gyro_x, gyro_y, gyro_z;                 // rad/s
  float mag_x, mag_y, mag_z;                    // µT
} imu_data_t;
```

### **4.2 OBD-II BLE Polling (NimBLE-Arduino)**
**File:** `src/ble_obd2.c`
- **Function:** `ble_obd2_init()` — Scan for Veepeak device; store MAC(s) in NVS
- **Function:** `ble_obd2_poll_speed()` — Send `ATZ\r\nAT@1\r\nATSP0\r\n010D 1\r` and parse response
- **Fallback:** If BLE disconnects for >5 sec, infer speed from IMU motion + GPS-denied mode
- **Output:** Global `speed_kmh` and `speed_valid` flag

```c
typedef struct {
  uint8_t mac[6];
  uint16_t speed_kmh;
  uint32_t last_update_ms;
  bool is_connected;
} ble_obd2_state_t;
```

### **4.3 Power Gating (High-Side P-Channel MOSFET)**
**File:** `src/power_control.c`
- **Function:** `backlight_mosfet_on()` — Pull GPIO18 (gate pin) LOW (via N-channel pull-down on a small PNP stage or direct low-side driver)
- **Function:** `backlight_mosfet_off()` — Release GPIO18 to float HIGH (pull-up resistor on MOSFET gate)
- **Protection:** Soft-start RC circuit (100 Ω + 10 µF) to prevent inrush current spike
- **Verification:** ADC sample VDD rail voltage; if <2.9V during boot, skip backlight and log error

### **4.4 Ring Log (Circular Flash Storage)**
**File:** `src/ringlog.c`
- **Layout:** LittleFS partition (1 MB = 1024 sectors × 1024 bytes) or microSD with FAT32
- **Ring Buffer:** Preallocated 1024-sector log file; write pointer wraps on overflow
- **Sample Size:** 32 bytes (uint32_t timestamp + 3 × float accel + 3 × float gyro + 3 × float mag + uint8_t battery%)
- **Write Rate:** ~3.2 KB/s at 100 samples/sec → ~300 seconds (5 min) per 1 MB before wrap
- **Compression (Optional):** Store 10 Hz deltas only; full frame every 10 sec

```c
typedef struct {
  uint32_t timestamp_ms;      // 4 bytes
  int16_t accel[3];           // 6 bytes (quantized to 0.01 m/s²)
  int16_t gyro[3];            // 6 bytes (quantized to 0.1 rad/s)
  int16_t mag[3];             // 6 bytes (quantized to 1 µT)
  uint16_t speed_kmh;         // 2 bytes
  uint8_t battery_pct;        // 1 byte
  uint8_t flags;              // 1 byte (trip_id, reserved)
} __attribute__((packed)) ringlog_sample_t;  // 32 bytes total
```

**Trip Files:**
- File format: `trips/YYYYMMDD_HHMMSS_<vehicle>.trip`
- Header (128 bytes): start time, vehicle ID, OBD-II MAC, trip duration
- Body: N × ringlog_sample_t
- Finalize on: speed = 0 for 2 min + motion = 0

### **4.5 Battery Management (ADC + CN3058)**
**File:** `src/battery.c`
- **ADC Pin:** GPIO4 (1.1 V reference, 12-bit) → map to 0–4.2V LiFePO4
- **Sampling:** Every 1 sec in Core 1
- **Algorithm:**
  - If Vbat > 3.5V → 100%
  - If Vbat < 2.5V → 0% (deep cutoff for LiFePO4)
  - Linear interpolation between (don't use logarithmic for LiFePO4)
- **Alerts:** If battery < 10% and not charging, disable BLE polling; if < 5%, shut down
- **CN3058 Monitoring:** No feedback from charger IC; infer charging if Vbat rising over 10 sec window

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
   ├─ RTC_GPIO (IMU INT) → ACTIVE mode
   └─ Power-on reset → Check battery; if < 2%, hold in sleep

2. imu_init()
   - Configure SHTP, enable gravity-compensated linear accel, arm INT pin
   
3. ble_obd2_init()
   - Load MAC(s) from NVS; start BLE scan for 10 sec
   
4. ringlog_init()
   - Open or create current trip file in LittleFS
   - Load last sample timestamp to resume logging
   
5. lvgl_init()
   - Initialize display controller
   - Backlight MOSFET ON (GPIO18 LOW)
   
6. wifi_credentials_check()
   - If not stored in NVS, block until user provides via Bluetooth provisioning
   
7. xTaskCreate(sensor_task, "sensor", 4096, NULL, 20, NULL);  // Core 0
   xTaskCreate(ui_task, "ui", 8192, NULL, 15, NULL);           // Core 1
```

---

## 6. Wireless Protocols

### **BLE (OBD-II Polling)**
- **Advertise Mode:** Scan for Veepeak OBDCheck BLE (MAC address stored in NVS)
- **MTU:** Negotiate 256 bytes if available; fallback to 23 bytes (BLE default)
- **Service:** Veepeak proprietary UART-over-BLE service (UUID `FFF0 / FFF1`)
- **Command Format:**
  ```
  ATZ\r\n              // Reset adapter
  AT@1\r\n             // Set to Hyundai/Subaru OBD-II protocol
  ATSP0\r\n            // Auto-detect protocol
  010D 1\r\n           // Poll speed (PID), immediate return
  ```
- **Response Parsing:**
  ```
  41 0D 2F\r\n         // Response header (41 = 0x01 + 0x40) + 0x0D + data byte
  // Decode: speed_kmh = 0x2F = 47 km/h
  ```

### **Wi-Fi (Home Assistant Upload)**
- **Mode:** Station (STA) only; no softAP
- **Connection:** WPA2-PSK to home SSID stored in NVS
- **Power Save:** Modem sleep + minimal polling interval
- **Timeout:** 10 sec to connect; if fail, skip upload and retry in 24 hours

---

## 7. Error Handling & Fallbacks

| Error | Detection | Fallback |
|-------|-----------|----------|
| **IMU Offline** | No I2C ACK for 5 sec | Log warning, infer motion from battery voltage ripple |
| **OBD-II Disconnected** | No BLE packet for 10 sec | Use IMU acceleration as proxy for speed; show "🔗 ?" in UI |
| **Battery Critical** | Vbat < 2.5V | Log final sample, halt logging, deep sleep (wake only on mains power) |
| **Wi-Fi Upload Failed** | No HTTP 200 after 3 retries | Enqueue trip file for retry in 24 hours; don't delete local copy |
| **Storage Full** | LittleFS write fails | Halt new logging; erase oldest trips; alert user via haptic + screen notification |

---

## 8. Compile & Flash

**Build System:** ESP-IDF v5.1+ with CMake
```bash
# Install dependencies
pip install esptool

# Configure
idf.py set-target esp32s3
idf.py menuconfig
  # Set partition table: custom
  # Allocate LittleFS partition: 1 MB at offset 0x2F0000
  # Enable BLE + Wi-Fi

# Build & Flash
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

**Core Libraries:**
- **NimBLE-Arduino** (BLE): `components/nimble/`
- **LVGL v8.3+** (UI): `components/lvgl/`
- **esp_http_client** (Wi-Fi): built-in ESP-IDF
- **LittleFS** (Flash): built-in ESP-IDF

---

## 9. Testing Checklist

- [ ] IMU calibration (level on dash, verify gravity = 1G on Z axis)
- [ ] OBD-II polling: mock Veepeak with real vehicle or test bench clone
- [ ] Power gating: measure backlight supply voltage with multimeter (should drop to 0V in sleep)
- [ ] Battery voltage mapping: compare ADC reading to multimeter across full charge range
- [ ] Ring-log file integrity: upload log file to Home Assistant, verify JSON parseable
- [ ] Deep sleep draw: measure total current with ammeter (target < 20 µA)
- [ ] Wake latency: time from IMU motion to display on (target < 2 sec)
- [ ] 24-hour standby: charge fully, park in dark garage, check voltage after 24h (should be >80%)
