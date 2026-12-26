# Firmware Update Guide — Solar Car Telemetry Display

This guide covers every method for loading and updating firmware onto the
Waveshare ESP32-S3-Touch-LCD-3.5, from your very first flash through routine
wireless updates.

---

## Overview

| Method | When to Use | Cable Required? |
|--------|-------------|-----------------|
| [USB — Arduino IDE](#method-a-usb--arduino-ide) | First flash, recovery | ✅ Yes |
| [USB — PlatformIO](#method-b-usb--platformio) | First flash, recovery | ✅ Yes |
| [OTA — Arduino IDE](#method-c-ota--arduino-ide) | Routine updates | ❌ No |
| [OTA — PlatformIO](#method-d-ota--platformio) | Routine updates | ❌ No |

**Rule of thumb:** Flash via USB once. Use OTA for everything after that.

---

## Before Any Flash — One-Time Setup

### 1. Edit `config.h`

Open `firmware/solar_telemetry/config.h` and fill in your details:

```cpp
// Wi-Fi (the network the device will connect to when parked at home)
#define WIFI_SSID       "YourNetworkName"
#define WIFI_PASSWORD   "YourNetworkPassword"

// Home Assistant webhook URL
#define HA_WEBHOOK_URL  "http://homeassistant.local:8123/api/webhook/car_telemetry"

// OTA — CHANGE THE PASSWORD before your first flash
#define OTA_HOSTNAME    "solar-telemetry"   // device appears as solar-telemetry.local
#define OTA_PASSWORD    "your-secret-here"  // used for wireless update authentication
```

> ⚠️ **Never commit real Wi-Fi credentials or passwords to a public repository.**
> Keep `config.h` in `.gitignore` on your personal machine if sharing the repo.

### 2. Install the Arduino-ESP32 Core

If using Arduino IDE:

1. Open **File → Preferences**
2. Add to *Additional Boards Manager URLs*:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Open **Tools → Board → Boards Manager**, search `esp32`, install **esp32 by Espressif Systems** (v3.x)

If using PlatformIO, the core is downloaded automatically on first build.

### 3. Install Required Libraries

**Arduino IDE** — install each via **Tools → Manage Libraries**:

| Library Name | Author | Version |
|---|---|---|
| LovyanGFX | lovyan03 | ≥ 1.1.16 |
| lvgl | LVGL | 8.3.x (not 9.x) |
| NimBLE-Arduino | h2zero | ≥ 1.4.2 |
| Adafruit BNO08x | Adafruit | ≥ 1.2.3 |
| Adafruit BusIO | Adafruit | ≥ 1.14.5 |
| ArduinoJson | Benoit Blanchon | ≥ 7.1.0 |

**PlatformIO** — libraries are defined in `firmware/platformio.ini` and downloaded automatically on first build.

### 4. Configure `lv_conf.h` for LVGL

LVGL requires a configuration file. After installing the lvgl library:

1. Find the lvgl library folder (e.g. `~/Documents/Arduino/libraries/lvgl/`)
2. Copy `lv_conf_template.h` → one level up, rename to `lv_conf.h`
   ```
   ~/Documents/Arduino/libraries/lv_conf.h
   ```
3. Open it and change:
   ```c
   #if 0  →  #if 1          // line ~15, enables the config
   #define LV_FONT_MONTSERRAT_12  0  →  1
   #define LV_FONT_MONTSERRAT_24  0  →  1
   #define LV_FONT_MONTSERRAT_48  0  →  1
   ```

PlatformIO users: `lv_conf.h` is handled via the `build_flags` in `platformio.ini`.

---

## Method A: USB — Arduino IDE

**Use for:** First-ever flash, or recovering from a failed OTA update.

### Step 1 — Connect the board

Plug the Waveshare board into your computer via the **USB-C port labeled "USB"**
(not "UART" if there are two). A new serial port will appear:

- **macOS/Linux:** `/dev/ttyACM0` or `/dev/ttyUSB0`
- **Windows:** `COM3` (or similar — check Device Manager)

### Step 2 — Board settings

Go to **Tools** and set:

| Setting | Value |
|---------|-------|
| Board | `ESP32S3 Dev Module` |
| Port | Select the new COM/tty port |
| Flash Mode | `QIO 80MHz` |
| Flash Size | `16MB (128Mb)` |
| Partition Scheme | `Custom` → browse to `firmware/partitions_ota_16mb.csv` |
| PSRAM | `OPI PSRAM` |
| Upload Speed | `921600` |
| Core Debug Level | `None` (or `Info` while debugging) |

> ⚠️ **Partition Scheme must be "Custom" pointing to `partitions_ota_16mb.csv`.**
> Any other selection will disable OTA capability.

### Step 3 — Open the sketch

**File → Open** → navigate to `firmware/solar_telemetry/solar_telemetry.ino`

### Step 4 — Upload

Click **Upload** (→ arrow). You'll see:

```
Connecting...
Chip is ESP32-S3 (revision v0.2)
Uploading stub...
Wrote 1234567 bytes in 14.2 seconds
Hash of data verified.
Leaving...
Hard resetting via RTS pin...
```

### Step 5 — Verify boot

Open **Tools → Serial Monitor**, set baud to **115200**. Expected output:

```
[BOOT] Solar Telemetry v1.0 starting...
[BOOT] I2C scan: found 0x20 (TCA9554), 0x34 (AXP2101), 0x51 (PCF85063)
[BOOT] TCA9554 init OK — LCD reset released
[BOOT] AXP2101: BAT charging disabled (using external CN3058 charger)
[BOOT] ST7796 display init OK
[BOOT] Backlight ON
[BOOT] LittleFS mounted OK
[BOOT] IMU: BNO085 not found at 0x4B — running without IMU
[BOOT] STATE → STATE_DRIVING (bench mode — no sleep on USB power)
```

The display will illuminate and show the Gauge tile. ✅

---

## Method B: USB — PlatformIO

**Use for:** First flash or recovery, preferred by developers.

### Step 1 — Install PlatformIO

Install the [PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode)
for VS Code, or install the CLI:
```bash
pip install platformio
```

### Step 2 — Open the project

Open the `firmware/` folder as a PlatformIO project (it contains `platformio.ini`).

### Step 3 — Upload

```bash
cd firmware
pio run --target upload
```

PlatformIO automatically:
- Downloads all libraries defined in `platformio.ini`
- Compiles the firmware
- Flashes via USB at 921600 baud

To monitor serial output immediately after flash:
```bash
pio run --target upload && pio device monitor --baud 115200
```

---

## Method C: OTA — Arduino IDE

**Use for:** All routine firmware updates after first USB flash.

### When OTA is available

The device opens its OTA update window **automatically** every time it parks at
home Wi-Fi, after uploading trip logs to Home Assistant. The Status tile on the
display will show:

```
OTA: Ready (112s left)
```

You have **120 seconds** (configurable via `OTA_WINDOW_SEC` in `config.h`) to
start the upload before the device goes to sleep.

### Step 1 — Connect your computer to the same Wi-Fi network

The device and your computer must be on the same local network
(e.g. your home Wi-Fi). The device advertises itself via mDNS as
`solar-telemetry.local`.

Verify it's reachable:
```bash
ping solar-telemetry.local
```
Expected: responses from `192.168.x.x`.

### Step 2 — Select the network port in Arduino IDE

Go to **Tools → Port**. Under **Network Ports** you should see:

```
solar-telemetry.local at 192.168.1.xxx (esp32)
```

Select it. If it doesn't appear, wait a few seconds and re-open the menu —
mDNS discovery can take 5–10 seconds.

> **Tip:** If `solar-telemetry.local` never appears on Windows, install
> [Bonjour for Windows](https://support.apple.com/kb/DL999) (mDNS service).

### Step 3 — Upload

Click **Upload**. Arduino IDE will prompt:

```
Enter OTA password:
```

Enter the value of `OTA_PASSWORD` from your `config.h`. The upload proceeds:

```
Uploading...
[====================] 100%
OTA update complete — device rebooting
```

The device reboots into the new firmware automatically. The Status tile will
briefly show `OTA: Done — rebooting` before restarting.

---

## Method D: OTA — PlatformIO

**Use for:** Routine updates with a command-line workflow.

### Step 1 — Wait for OTA window

Drive home, let the device park and connect to Wi-Fi. Watch the Status tile
for `OTA: Ready`.

### Step 2 — Upload wirelessly

```bash
cd firmware
pio run --target upload --upload-port solar-telemetry.local
```

PlatformIO will prompt for the OTA password if not set in the environment.
To avoid the prompt, set it once:

```bash
# macOS/Linux
export PLATFORMIO_OTA_PASSWORD="your-secret-here"

# Windows PowerShell
$env:PLATFORMIO_OTA_PASSWORD = "your-secret-here"
```

Or add it permanently to `platformio.ini` (do not commit this file if public):
```ini
upload_protocol = espota
upload_port     = solar-telemetry.local
upload_flags    =
    --auth=your-secret-here
```

---

## Verifying a Successful Update

After any update (USB or OTA):

1. Open Serial Monitor at **115200 baud**
2. Confirm the new firmware version appears in the boot log:
   ```
   [BOOT] Solar Telemetry v1.1 starting...
   ```
3. Check the **Status tile** — it shows the firmware version in the bottom row

To embed a version string, edit this line in `solar_telemetry.ino`:
```cpp
#define FIRMWARE_VERSION "1.1"
```

---

## Troubleshooting

### "Port not found" on first USB flash
- Try the other USB-C port if the board has two
- Install the CP210x or CH340 USB driver for your OS
- On Linux: add your user to the `dialout` group: `sudo usermod -a -G dialout $USER`

### Upload stuck at "Connecting..."
Hold the **BOOT** button on the board while clicking Upload, release after
"Connecting..." appears. This forces bootloader mode.

### OTA: `solar-telemetry.local` doesn't appear in Arduino IDE
- Confirm device is connected to Wi-Fi (check Status tile: "Wi-Fi: Connected")
- Confirm Status tile shows `OTA: Ready (Xs left)` — not "Idle"
- Try using the IP address directly: **Tools → Port → Enter IP** and type `192.168.x.xxx:3232`
- On Windows, install Bonjour for mDNS resolution

### OTA window expired before upload started
Drive home again or temporarily increase `OTA_WINDOW_SEC` in `config.h`:
```cpp
#define OTA_WINDOW_SEC  300  // 5 minutes
```
Re-flash via USB with the new value, then OTA will work for all future updates.

### OTA upload failed mid-flash
No action needed — the ESP32 partition scheme guarantees safe rollback. The
device will boot back into the previous working firmware automatically.

### Display stays black after first flash
The TCA9554 I/O expander must be initialized before the LCD. If the display
stays black, check the Serial Monitor for:
```
[BOOT] TCA9554 init FAILED at 0x20
```
This means the I2C bus isn't communicating. Verify GPIO 7 (SCL) and GPIO 8
(SDA) connections and that the board is powered fully (use USB, not just 3.3V).

---

## Update Checklist

Use this before each update:

- [ ] `config.h` edited with correct Wi-Fi, HA URL, OTA password
- [ ] `FIRMWARE_VERSION` string incremented in `solar_telemetry.ino`
- [ ] Sketch compiles without errors locally before uploading
- [ ] For USB: partition scheme set to `Custom → partitions_ota_16mb.csv`
- [ ] For OTA: Status tile shows `OTA: Ready` before clicking Upload
- [ ] After update: Serial Monitor confirms new version in boot log

---

## Quick Reference

```
First flash ever          →  USB (Method A or B), one time only
Routine code changes      →  OTA (Method C or D), no cable needed
Bricked / OTA broken      →  USB recovery (Method A or B)
Change Wi-Fi or password  →  Edit config.h → USB flash (OTA creds changed)
```

**OTA window:** Opens automatically after home Wi-Fi trip log upload.
**Duration:** 120 seconds (configurable).
**Hostname:** `solar-telemetry.local`
**Port:** `3232`
