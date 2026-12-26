# Solar Car Telemetry Firmware

Arduino-ESP32 firmware for the **Waveshare ESP32-S3-Touch-LCD-3.5** (board revision "3.5": ST7796 SPI display + FT6336 capacitive touch).

---

## ⚠️ CRITICAL SAFETY NOTE

**LiFePO4 / AXP2101 charging — READ BEFORE POWERING ON**

This project uses a **LiFePO4 3.2 V 1500 mAh** cell charged by an external **CN3058** charger module.  The AXP2101 PMIC on the Waveshare board is designed for Li-Ion (4.2 V cutoff).

- **The firmware explicitly disables AXP2101 battery charging** at boot (register 0x18, `CHG_EN` bit cleared).  
- **Do NOT re-enable AXP2101 charging.** Charging a LiFePO4 cell to 4.2 V will cause overcharge, potentially venting or fire.  
- The BAT pin on the board is left disconnected.  Power enters via the USB-C / VBUS from the 5 V boost output of the CN3058 charger circuit.  
- If you replace the battery chemistry, **audit the charging configuration before powering on**.

---

## Required Arduino Libraries

Install via **Arduino IDE → Tools → Manage Libraries…** or via the Library Manager search box:

| Library | Author | Version | Notes |
|---------|--------|---------|-------|
| **LovyanGFX** | lovyan03 | ≥ 1.1.16 | Display driver (ST7796 SPI) |
| **lvgl** | LVGL | **8.3.x** (not v9) | UI framework |
| **NimBLE-Arduino** | h2zero | ≥ 1.4.2 | BLE OBD-II client |
| **Adafruit BNO08x** | Adafruit | ≥ 1.2.3 | IMU driver |
| **Adafruit BusIO** | Adafruit | ≥ 1.14.5 | Dependency of BNO08x |
| **ArduinoJson** | Benoit Blanchon | ≥ 7.1.0 | JSON payload builder |

> **Important for lvgl:** After installing, copy `lvgl/lv_conf_template.h` to your Arduino libraries folder as `lv_conf.h` and set `#define LV_CONF_INCLUDE_SIMPLE 1` or configure the fonts you need. At minimum enable `LV_FONT_MONTSERRAT_14`, `LV_FONT_MONTSERRAT_16`, `LV_FONT_MONTSERRAT_18`, `LV_FONT_MONTSERRAT_24`, `LV_FONT_MONTSERRAT_48`.

---

## Arduino IDE Board Settings

| Setting | Value |
|---------|-------|
| **Board** | `ESP32S3 Dev Module` |
| **Flash Size** | `16MB (128Mb)` |
| **PSRAM** | `OPI PSRAM` |
| **Partition Scheme** | `Custom` (use `partitions_ota_16mb.csv`) |
| **Upload Speed** | `921600` |
| **USB CDC On Boot** | `Enabled` (for Serial over USB) |
| **Core Debug Level** | `None` (or `Warn` during development) |

---

## First-Time Setup

### a. Edit `config.h`

Open `firmware/solar_telemetry/config.h` and set:

```cpp
#define WIFI_SSID        "YourNetworkName"
#define WIFI_PASSWORD    "YourPassword"
#define HA_WEBHOOK_URL   "http://homeassistant.local:8123/api/webhook/car_telemetry"
```

### b. Board revision 3.5B (AXS15231B integrated touch/display)

If your board has **revision "3.5B"** (QSPI display + integrated touch, different chip), you need to change the display driver in `board_init.h`:

- Replace `lgfx::Panel_ST7796` with `lgfx::Panel_AXS15231B`
- Change `lgfx::Bus_SPI` to `lgfx::Bus_QSPI`
- Update pin config to match the 3.5B schematic

The standard 3.5 (ST7796) firmware will produce a blank or corrupted display on 3.5B hardware.

### c. Flash the firmware

1. Connect the board via USB-C
2. In Arduino IDE: **Sketch → Upload** (or Ctrl+U)
3. Open **Serial Monitor** at **115200 baud**

### d. Expected Serial output on first boot

```
[Boot] Solar Telemetry v1.0.0
[Boot] Wake reason: 0
[board_init] I2C initialized (SDA=8, SCL=7, 400kHz)
[I2C] Bus scan:
[I2C]   Found device at 0x20   ← TCA9554
[I2C]   Found device at 0x34   ← AXP2101
[I2C]   Found device at 0x38   ← FT6336 touch
[I2C]   Found device at 0x51   ← PCF85063 RTC
[I2C]   Found device at 0x6B   ← QMI8658 IMU
[I2C]   5 device(s) found
[TCA9554] Init OK — LCD reset pulsed via EXIO1
[AXP2101] BAT charging DISABLED. Using external CN3058 LiFePO4 charger.
[board_init] Initializing display (ST7796)...
[board_init] Display OK
[board_init] Backlight set to 200/255
[board_init] Board initialization complete
[Logger] LittleFS mounted. Pending trip files: 0
[Boot] Starting FreeRTOS tasks...
[Boot] Setup complete
[IMU] Initializing BNO085...
[IMU] BNO085 NOT FOUND at 0x4B — operating without IMU   ← if not connected yet
[OBD] BLE initialized — starting scan for Veepeak adapter
[UI] LVGL tileview initialized (4 tiles)
```

If `[TCA9554] ERROR: device not found` appears, the display will remain blank — check I2C wiring.

---

## OTA (Over-The-Air) Updates

After the first USB flash, all future updates can be done wirelessly.

### How it works
Every time the device parks at home and connects to Wi-Fi (after uploading trip
logs), it opens an OTA window for `OTA_WINDOW_SEC` seconds (default: 120 s).
During this window, upload a new build from Arduino IDE or PlatformIO — no USB
cable needed.

### Arduino IDE
1. Tools → Port → select **solar-telemetry.local** (appears under Network Ports)
2. Sketch → Upload (you'll be prompted for OTA password from `config.h`)

### PlatformIO
```bash
pio run --target upload --upload-port solar-telemetry.local
```

### Important notes
- **Change `OTA_PASSWORD`** in `config.h` before your first flash (default is `changeme123`)
- The OTA window opens **only when parked at home Wi-Fi** — not while driving
- Status tile shows countdown: "OTA: Ready (87s left)"
- If the update fails mid-flash, the device automatically boots the previous app
  slot (safe rollback guaranteed by ESP32 OTA partition scheme)
- Partition scheme: 4 MB per slot + 7.9 MB LittleFS — plenty of room for growth

---

## OBD-II Pairing (Veepeak OBDCheck BLE)

1. Plug the Veepeak adapter into the car's OBD-II port (under dash, driver's side)
2. Turn the ignition to ACC or ON
3. The firmware will automatically scan and connect — no pairing step needed in most cases
4. Watch Serial Monitor for `[OBD] Found adapter:` and `[OBD] AT init complete`

---

## Home Assistant Webhook Setup

1. In HA: **Settings → Automations → Create Automation**
2. Trigger: **Webhook** — set the webhook ID to `car_telemetry`
3. The firmware POSTs JSON:
   ```json
   {
     "vehicle": "unknown",
     "trip_file": "trip_1234567890.csv",
     "records": [
       {"ts": 1234567, "speed_mph": 42.1, "ax": 0.1, "ay": -0.2, "az": 9.8}
     ],
     "record_count": 360
   }
   ```

---

## PlatformIO (Alternative)

A `platformio.ini` is included. With PlatformIO installed:

```bash
cd firmware
pio run --target upload
pio device monitor
```

---

## File Structure

```
firmware/
├── solar_telemetry/
│   ├── solar_telemetry.ino   Main sketch, FreeRTOS tasks, state machine
│   ├── config.h              All pins, UUIDs, Wi-Fi, HA, OTA settings — EDIT THIS
│   ├── board_init.h/.cpp     TCA9554 → AXP2101 → ST7796 init chain
│   ├── ui.h/.cpp             LVGL v8 tileview (Gauge/Graph/Trips/Status)
│   ├── imu.h/.cpp            Adafruit BNO08x wrapper (linear accel @ 100 Hz)
│   ├── obd.h/.cpp            NimBLE Veepeak client (AT init + 010D polling)
│   ├── logger.h/.cpp         LittleFS CSV trip logging
│   ├── uploader.h/.cpp       Wi-Fi HTTP POST to Home Assistant + OTA trigger
│   └── ota.h/.cpp            ArduinoOTA wrapper (120 s post-upload window)
├── README.md                 This file
├── partitions_ota_16mb.csv   Custom partition table (4 MB OTA×2 + 7.9 MB LittleFS)
└── platformio.ini            PlatformIO project config
```
