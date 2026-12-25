# Home Assistant Integration Design — Car Telemetry Data Logger

## 1. Overview

The telemetry display uploads trip logs via HTTPS webhooks to a local Home Assistant instance. This design stores trip data, provides real-time entities for dashboards, and enables automations for analysis and alerts.

**Key Features:**
- **Webhook Receiver:** Accepts JSON trip payloads from the ESP32-S3
- **Trip Database:** Store historical trips in HA's database with vehicle tagging
- **Entities:** Create template sensors for latest trip stats (max G, duration, distance)
- **Automations:** Notify user on high acceleration events; trigger cleanup scripts
- **REST API:** Query trips by date/vehicle for export to InfluxDB or Power BI

---

## 2. Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    Home Assistant Core                       │
├─────────────────────────────────────────────────────────────┤
│                                                               │
│  ┌────────────────────────────────────────────────────────┐  │
│  │  Webhook Integration (`webhook_id`)                   │  │
│  │  POST /api/webhook/<webhook_id>  [JSON trip]          │  │
│  │  → Automation triggers                                │  │
│  └────────────────────────────────────────────────────────┘  │
│                              ↓                                │
│  ┌────────────────────────────────────────────────────────┐  │
│  │  Automation: `telemetry_trip_received`                │  │
│  │  • Parse trip payload                                 │  │
│  │  • Call service: `python_script.log_trip`             │  │
│  │  • Set template sensors                               │  │
│  │  • Notify user (optional)                             │  │
│  └────────────────────────────────────────────────────────┘  │
│                              ↓                                │
│  ┌────────────────────────────────────────────────────────┐  │
│  │  Python Script: `python_scripts/log_trip.py`          │  │
│  │  • Write trip JSON to `/config/car_telemetry/`        │  │
│  │  • Index into SQLite (if installed)                   │  │
│  │  • Call REST endpoint on InfluxDB (optional)          │  │
│  └────────────────────────────────────────────────────────┘  │
│                              ↓                                │
│  ┌────────────────────────────────────────────────────────┐  │
│  │  File Storage & Templates                             │  │
│  │  `/config/car_telemetry/trips/`                       │  │
│  │  `/config/car_telemetry/index.json`                   │  │
│  │  Template Sensors (last_trip_max_g, etc.)             │  │
│  └────────────────────────────────────────────────────────┘  │
│                                                               │
└─────────────────────────────────────────────────────────────┘
     ↑                              ↑
     │ POST                         │ Query
     │                              │
     └──────────────────┬───────────┘
                        │
                 ┌──────┴──────┐
                 │   Grafana   │  (optional)
                 │ InfluxDB    │  (optional)
                 └─────────────┘
```

---

## 3. Webhook Configuration

### **3.1 Enable Webhooks in Home Assistant**

**File:** `config/configuration.yaml`
```yaml
automation: !include automations.yaml
python_script: !include_dir_named python_scripts

# No special webhook config needed; it's built-in
# Just create automations in the UI
```

**OR via YAML Automation:**
```yaml
# config/automations.yaml

- id: telemetry_trip_received
  alias: "Car Telemetry: Trip Received"
  mode: queued
  trigger:
    platform: webhook
    webhook_id: "car_telemetry_v1"
  action:
    - service: python_script.log_trip
      data:
        payload: "{{ trigger.json }}"
        vehicle: "{{ trigger.json.vehicle }}"
    - service: notify.mobile_app_<device>
      data:
        title: "🚗 Trip Logged"
        message: >
          {{ trigger.json.vehicle }}: {{ (trigger.json.duration_sec / 60) | int }}m,
          {{ trigger.json.distance_km | round(1) }} km, max {{ trigger.json.max_accel_g | round(2) }}G
```

**Webhook URL (for ESP32-S3 firmware):**
```
https://<home_assistant_url>:8123/api/webhook/car_telemetry_v1
```

(Or use Nabu Casa cloud: `https://cloud.nabucasa.com/abcd1234/api/webhook/car_telemetry_v1`)

---

## 4. Trip Payload Schema

**POST Body (JSON):**
```json
{
  "vehicle": "2023_Tucson",
  "obd2_mac": "AA:BB:CC:DD:EE:FF",
  "trip_start": "2024-12-25T14:32:00Z",
  "trip_end": "2024-12-25T14:37:32Z",
  "duration_sec": 332,
  "sample_count": 3320,
  "max_accel_g": 0.95,
  "max_accel_component": "x",
  "distance_km": 2.4,
  "battery_start_pct": 95,
  "battery_end_pct": 92,
  "solar_charge_ma": 450,
  "samples": [
    {
      "ts_offset_ms": 0,
      "speed_kmh": 0,
      "accel_x_g": 0.05,
      "accel_y_g": 0.02,
      "accel_z_g": 0.98,
      "gyro_x_rad_s": 0.001,
      "gyro_y_rad_s": -0.002,
      "gyro_z_rad_s": 0.0,
      "battery_pct": 95
    },
    {
      "ts_offset_ms": 100,
      "speed_kmh": 15,
      "accel_x_g": 0.12,
      "accel_y_g": 0.08,
      "accel_z_g": 0.97,
      "gyro_x_rad_s": 0.015,
      "gyro_y_rad_s": -0.001,
      "gyro_z_rad_s": 0.05,
      "battery_pct": 95
    }
  ]
}
```

**Compressed Variant (optional, for bandwidth):**
If network is slow, the ESP32-S3 can omit `samples` and send only aggregates:
```json
{
  "vehicle": "2023_Tucson",
  "trip_start": "2024-12-25T14:32:00Z",
  "trip_end": "2024-12-25T14:37:32Z",
  "max_accel_g": 0.95,
  "distance_km": 2.4,
  "compressed": true
}
```
(Local ringlog file is kept on ESP32-S3 for detailed replay.)

---

## 5. Data Storage

### **5.1 File-Based Storage (Primary)**

**Directory Structure:**
```
/config/car_telemetry/
├── config.json              # Vehicle profiles, webhook URL, settings
├── index.json               # Trip index (sortable by date, vehicle, max_g)
├── trips/
│   ├── 20241225_143200_2023_Tucson.json
│   ├── 20241225_154532_2023_Tucson.json
│   ├── 20241225_161045_2015_Legacy.json
│   └── ...
└── archive/
    └── 2024-12/           # Compressed backups (gzip)
        └── ...
```

**Trip File Example:** `trips/20241225_143200_2023_Tucson.json`
```json
{
  "vehicle": "2023_Tucson",
  "obd2_mac": "AA:BB:CC:DD:EE:FF",
  "trip_start_iso": "2024-12-25T14:32:00Z",
  "trip_end_iso": "2024-12-25T14:37:32Z",
  "metadata": {
    "duration_sec": 332,
    "max_accel_g": 0.95,
    "max_accel_component": "x",
    "distance_km": 2.4,
    "avg_speed_kmh": 26.1,
    "battery_start_pct": 95,
    "battery_end_pct": 92,
    "sample_count": 3320
  },
  "samples": [
    {"ts": 0, "speed": 0, "ax": 0.05, "ay": 0.02, "az": 0.98, "batt": 95},
    ...
  ]
}
```

**Index File:** `index.json`
```json
{
  "version": 1,
  "last_updated_iso": "2024-12-25T14:37:32Z",
  "trip_count": 42,
  "vehicles": ["2023_Tucson", "2015_Legacy"],
  "trips": [
    {
      "file": "trips/20241225_143200_2023_Tucson.json",
      "vehicle": "2023_Tucson",
      "trip_start": "2024-12-25T14:32:00Z",
      "duration_sec": 332,
      "max_accel_g": 0.95,
      "distance_km": 2.4,
      "file_size_bytes": 456789
    },
    ...
  ]
}
```

**Config File:** `config.json`
```json
{
  "version": 1,
  "vehicles": [
    {
      "name": "2023_Tucson",
      "obd2_mac": "AA:BB:CC:DD:EE:FF",
      "enabled": true
    },
    {
      "name": "2015_Legacy",
      "obd2_mac": "11:22:33:44:55:66",
      "enabled": true
    }
  ],
  "storage": {
    "retention_days": 90,
    "archive_on_days": 30,
    "compress_archive": true
  },
  "notifications": {
    "high_accel_threshold_g": 1.5,
    "notify_on_aggressive_driving": true
  }
}
```

### **5.2 SQLite Integration (Optional, for Advanced Queries)**

If the user has `python-sqlite3` available, also log to a SQLite database:

**File:** `python_scripts/log_trip.py`
```python
import json
import sqlite3
from datetime import datetime

ha = data.get("hass")
payload = data.get("payload")

# Log to SQLite
db_path = "/config/car_telemetry/telemetry.db"
conn = sqlite3.connect(db_path)
cursor = conn.cursor()

# Create tables if not exist
cursor.execute("""
CREATE TABLE IF NOT EXISTS trips (
  id INTEGER PRIMARY KEY,
  vehicle TEXT,
  trip_start TEXT,
  trip_end TEXT,
  duration_sec INTEGER,
  max_accel_g REAL,
  distance_km REAL,
  sample_count INTEGER,
  created_at TEXT DEFAULT CURRENT_TIMESTAMP
)
""")

cursor.execute("""
CREATE TABLE IF NOT EXISTS samples (
  trip_id INTEGER,
  ts_offset_ms INTEGER,
  speed_kmh REAL,
  accel_x_g REAL,
  accel_y_g REAL,
  accel_z_g REAL,
  battery_pct INTEGER,
  FOREIGN KEY (trip_id) REFERENCES trips(id)
)
""")

# Insert trip
cursor.execute("""
INSERT INTO trips (vehicle, trip_start, trip_end, duration_sec, max_accel_g, distance_km, sample_count)
VALUES (?, ?, ?, ?, ?, ?, ?)
""", (
  payload["vehicle"],
  payload["trip_start"],
  payload["trip_end"],
  payload["duration_sec"],
  payload["max_accel_g"],
  payload["distance_km"],
  payload["sample_count"]
))

trip_id = cursor.lastrowid

# Insert samples (if not compressed)
if "samples" in payload:
  for sample in payload["samples"]:
    cursor.execute("""
    INSERT INTO samples (trip_id, ts_offset_ms, speed_kmh, accel_x_g, accel_y_g, accel_z_g, battery_pct)
    VALUES (?, ?, ?, ?, ?, ?, ?)
    """, (
      trip_id,
      sample.get("ts_offset_ms"),
      sample.get("speed_kmh"),
      sample.get("accel_x_g"),
      sample.get("accel_y_g"),
      sample.get("accel_z_g"),
      sample.get("battery_pct")
    ))

conn.commit()
conn.close()
```

---

## 6. Home Assistant Entities & Sensors

### **6.1 Template Sensors (Real-Time Display)**

**File:** `config/packages/car_telemetry.yaml`
```yaml
homeassistant:
  packages:
    car_telemetry: !include car_telemetry_package.yaml

---
# File: config/packages/car_telemetry_package.yaml

template:
  - sensor:
      - name: "Car Telemetry Last Trip Vehicle"
        unique_id: "car_telemetry_last_vehicle"
        state: >
          {% if states('input_text.last_trip_data') %}
            {{ (states('input_text.last_trip_data') | from_json).vehicle | default('N/A') }}
          {% endif %}

      - name: "Car Telemetry Last Trip Duration (min)"
        unique_id: "car_telemetry_last_duration"
        unit_of_measurement: "min"
        state: >
          {% if states('input_text.last_trip_data') %}
            {{ ((states('input_text.last_trip_data') | from_json).duration_sec / 60) | round(1) }}
          {% endif %}

      - name: "Car Telemetry Last Trip Max Acceleration"
        unique_id: "car_telemetry_last_max_accel"
        unit_of_measurement: "G"
        state: >
          {% if states('input_text.last_trip_data') %}
            {{ (states('input_text.last_trip_data') | from_json).max_accel_g | round(2) }}
          {% endif %}

      - name: "Car Telemetry Last Trip Distance"
        unique_id: "car_telemetry_last_distance"
        unit_of_measurement: "km"
        state: >
          {% if states('input_text.last_trip_data') %}
            {{ (states('input_text.last_trip_data') | from_json).distance_km | round(1) }}
          {% endif %}

  - binary_sensor:
      - name: "Car Telemetry Aggressive Driving Alert"
        unique_id: "car_telemetry_aggressive_alert"
        state: >
          {% if states('sensor.car_telemetry_last_trip_max_acceleration') != 'unknown' %}
            {{ (states('sensor.car_telemetry_last_trip_max_acceleration') | float(0)) > 1.5 }}
          {% else %}
            false
          {% endif %}

input_text:
  last_trip_data:
    name: "Last Trip Data (JSON)"
    max: 5000

automation:
  - id: telemetry_trip_received
    alias: "🚗 Car Telemetry: Trip Received"
    mode: queued
    trigger:
      platform: webhook
      webhook_id: car_telemetry_v1
    action:
      - service: input_text.set_value
        data:
          entity_id: input_text.last_trip_data
          value: "{{ trigger.json | to_json }}"
      
      - service: python_script.log_trip_to_file
        data:
          payload: "{{ trigger.json }}"
      
      - condition: template
        value_template: "{{ trigger.json.max_accel_g > 1.5 }}"
      
      - service: notify.mobile_app_<phone_name>
        data:
          title: "⚠️ Aggressive Driving Detected"
          message: >
            {{ trigger.json.vehicle }}: {{ trigger.json.max_accel_g | round(2) }}G max acceleration
          data:
            ttl: 0
            priority: high
```

---

## 7. Python Script for File Persistence

**File:** `python_scripts/log_trip_to_file.py`

```python
import json
import os
from pathlib import Path
from datetime import datetime

payload = data.get("payload", {})

# Create directory structure
trip_dir = Path("/config/car_telemetry/trips")
trip_dir.mkdir(parents=True, exist_ok=True)

# Generate filename from trip start time
trip_start = payload.get("trip_start", "")
try:
    dt = datetime.fromisoformat(trip_start.replace("Z", "+00:00"))
    filename = dt.strftime("%Y%m%d_%H%M%S") + f"_{payload.get('vehicle', 'unknown')}.json"
except:
    filename = f"trip_{datetime.now().isoformat()}.json"

filepath = trip_dir / filename

# Write trip JSON
with open(filepath, "w") as f:
    json.dump(payload, f, indent=2)

logger.info(f"Trip logged to {filepath}")

# Update index.json
index_file = Path("/config/car_telemetry/index.json")
index = {}
if index_file.exists():
    with open(index_file, "r") as f:
        index = json.load(f)
else:
    index = {"version": 1, "trips": []}

# Add entry to index
index["trips"] = index.get("trips", [])
index["trips"].insert(0, {
    "file": str(filepath.relative_to("/config")),
    "vehicle": payload.get("vehicle"),
    "trip_start": trip_start,
    "duration_sec": payload.get("duration_sec"),
    "max_accel_g": payload.get("max_accel_g"),
    "distance_km": payload.get("distance_km")
})

# Keep only last 100 trips in index (rest are archived)
index["trips"] = index["trips"][:100]
index["last_updated"] = datetime.now().isoformat()

# Write index
with open(index_file, "w") as f:
    json.dump(index, f, indent=2)

logger.info("Index updated")
```

---

## 8. REST API for External Tools

### **8.1 Query Latest Trips (curl)**

```bash
# Get index
curl -X GET http://homeassistant.local:8123/api/states/input_text.last_trip_data \
  -H "Authorization: Bearer YOUR_LONG_LIVED_TOKEN"

# Response:
# {
#   "entity_id": "input_text.last_trip_data",
#   "state": "{\"vehicle\": \"2023_Tucson\", ...}"
# }
```

### **8.2 Export to InfluxDB (Optional)**

Add to `python_scripts/log_trip_to_file.py`:

```python
import requests

influx_url = "http://influxdb.local:8086/write"
influx_db = "car_telemetry"
influx_token = "YOUR_INFLUX_TOKEN"

# Convert to InfluxDB line protocol
vehicle = payload.get("vehicle", "unknown")
max_accel = payload.get("max_accel_g", 0)
distance = payload.get("distance_km", 0)
duration = payload.get("duration_sec", 0)

line_protocol = f"""
trip,vehicle={vehicle} max_accel_g={max_accel},distance_km={distance},duration_sec={duration}
"""

try:
    response = requests.post(
        influx_url,
        params={"db": influx_db, "u": "telemetry", "p": influx_token},
        data=line_protocol
    )
    logger.info(f"InfluxDB write status: {response.status_code}")
except Exception as e:
    logger.error(f"InfluxDB write failed: {e}")
```

---

## 9. Dashboard Card (Lovelace)

**File:** `config/ui-lovelace.yaml` (or via UI editor)

```yaml
views:
  - title: "🚗 Car Telemetry"
    path: telemetry
    cards:
      - type: vertical-stack
        cards:
          - type: entities
            title: "Latest Trip"
            entities:
              - sensor.car_telemetry_last_trip_vehicle
              - sensor.car_telemetry_last_trip_duration_min
              - sensor.car_telemetry_last_trip_max_acceleration
              - sensor.car_telemetry_last_trip_distance
              - binary_sensor.car_telemetry_aggressive_driving_alert

          - type: custom:apexcharts-card
            title: "Recent Accelerations"
            update_interval: 60s
            series:
              - entity: sensor.car_telemetry_last_trip_max_acceleration
                name: "Max G"
                type: column
                color: >
                  {% if this.entity.state | float(0) > 1.5 %}
                    #FF5252
                  {% elif this.entity.state | float(0) > 1.0 %}
                    #FFA726
                  {% else %}
                    #66BB6A
                  {% endif %}

          - type: custom:markdown-card
            content: >
              # Trip History
              
              {% for trip in state_attr('sensor.car_telemetry', 'trips') | default([])[:10] %}
              - **{{ trip.vehicle }}** @ {{ trip.trip_start[:10] }}
                - Duration: {{ (trip.duration_sec / 60) | round(1) }}m
                - Max G: {{ trip.max_accel_g | round(2) }}
                - Distance: {{ trip.distance_km | round(1) }} km
              {% endfor %}
```

---

## 10. Automation Examples

### **10.1 Notify on High Acceleration**

```yaml
automation:
  - id: telemetry_aggressive_driving
    alias: "🚨 Aggressive Driving Alert"
    trigger:
      platform: template
      value_template: >
        {{ state_attr('binary_sensor.car_telemetry_aggressive_driving_alert', 'state') == 'on' }}
    action:
      - service: notify.mobile_app_<phone>
        data:
          title: "⚠️ Hard Acceleration Detected"
          message: >
            {{ states('sensor.car_telemetry_last_trip_vehicle') }}: 
            {{ states('sensor.car_telemetry_last_trip_max_acceleration') }}G
          data:
            tag: "aggressive_driving"
            group: "car_alerts"
```

### **10.2 Archive Old Trips**

```yaml
automation:
  - id: telemetry_archive_old_trips
    alias: "🗂️ Archive Old Trip Logs"
    trigger:
      platform: time
      at: "03:00:00"  # Daily at 3 AM
    action:
      - service: python_script.archive_old_trips
        data:
          retention_days: 90
          compress: true
```

**File:** `python_scripts/archive_old_trips.py`

```python
import json
import os
import gzip
import shutil
from pathlib import Path
from datetime import datetime, timedelta

retention_days = data.get("retention_days", 90)
compress = data.get("compress", True)

trip_dir = Path("/config/car_telemetry/trips")
archive_dir = Path("/config/car_telemetry/archive")
archive_dir.mkdir(parents=True, exist_ok=True)

cutoff_date = datetime.now() - timedelta(days=retention_days)

for trip_file in trip_dir.glob("*.json"):
    try:
        # Parse filename: YYYYMMDD_HHMMSS_vehicle.json
        date_str = trip_file.stem.split("_")[0]
        trip_date = datetime.strptime(date_str, "%Y%m%d")
        
        if trip_date < cutoff_date:
            # Move to archive
            year_month = trip_date.strftime("%Y-%m")
            month_archive = archive_dir / year_month
            month_archive.mkdir(parents=True, exist_ok=True)
            
            if compress:
                with open(trip_file, 'rb') as f_in:
                    with gzip.open(month_archive / f"{trip_file.name}.gz", 'wb') as f_out:
                        f_out.writelines(f_in)
                trip_file.unlink()
            else:
                shutil.move(str(trip_file), str(month_archive / trip_file.name))
            
            logger.info(f"Archived {trip_file.name}")
    except Exception as e:
        logger.error(f"Failed to archive {trip_file}: {e}")
```

---

## 11. Security Considerations

| Concern | Mitigation |
|---------|-----------|
| **Webhook Spoofing** | Validate X-HA-Request header or add bearer token to webhook URL |
| **Data Privacy** | Store trip files locally; encrypt at rest if sensitive |
| **OBD-II MAC Logging** | Fingerprints vehicle; redact in shared exports |
| **Wi-Fi Credentials** | Store in NVS with AES-128 encryption (ESP-IDF built-in) |
| **Sampling Rates** | Compress samples server-side to reduce storage footprint |

**Enhanced Webhook URL (with token):**
```
https://homeassistant.local:8123/api/webhook/car_telemetry_v1?token=<random_long_token>
```

**Validation in Automation:**
```yaml
trigger:
  platform: webhook
  webhook_id: car_telemetry_v1
  allowed_methods:
    - POST
condition:
  - condition: template
    value_template: "{{ trigger.json.vehicle in ['2023_Tucson', '2015_Legacy'] }}"
```

---

## 12. Deployment Steps

1. **Enable Python Scripts in Home Assistant:**
   - Add to `configuration.yaml`: `python_script:`
   - Create `python_scripts/` directory

2. **Create Webhook:**
   - Settings → Devices & Services → Automations → Create Automation
   - Trigger: Webhook (`car_telemetry_v1`)

3. **Create Storage Directory:**
   ```bash
   mkdir -p /config/car_telemetry/{trips,archive}
   chmod 755 /config/car_telemetry
   ```

4. **Configure Telemetry Package:**
   - Create `config/packages/car_telemetry.yaml` (see Section 6.1)

5. **Flash Firmware:**
   - Update ESP32-S3 firmware with HA webhook URL
   - Configure Wi-Fi SSID + PSK in first-boot Bluetooth provisioning

6. **Test Upload:**
   - Drive short trip in car
   - Return to garage; monitor `/config/car_telemetry/trips/` for new JSON file
   - Check Mobile App notification

---

## 13. Query Examples (for dashboards/exports)

### **SQLite: Get highest acceleration events**
```sql
SELECT vehicle, trip_start, trip_id, MAX(SQRT(accel_x_g^2 + accel_y_g^2 + accel_z_g^2)) as max_magnitude_g
FROM samples
JOIN trips ON trips.id = samples.trip_id
WHERE trip_start > datetime('now', '-7 days')
GROUP BY trip_id
ORDER BY max_magnitude_g DESC
LIMIT 10;
```

### **SQLite: Total distance by vehicle (last 30 days)**
```sql
SELECT vehicle, SUM(distance_km) as total_km, COUNT(*) as trip_count
FROM trips
WHERE trip_start > datetime('now', '-30 days')
GROUP BY vehicle;
```

### **REST API: Curl query**
```bash
curl -s "http://homeassistant.local:8123/api/template" \
  -H "Authorization: Bearer <token>" \
  -d '{"template": "{{ state_attr('"'"'input_text.last_trip_data'"'"', '"'"'value'"'"') }}"}' | jq .
```

---

## 14. Future Enhancements

- [ ] **Multi-device sync:** Share trips across phone/tablet via HA sync
- [ ] **Predictive maintenance:** Alert if aggressive driving pattern detected
- [ ] **Fuel economy tracking:** Correlate acceleration patterns with consumption
- [ ] **Geofencing:** Auto-categorize trips by location (commute vs. leisure)
- [ ] **Driver identification:** Use ML to detect driving style (if multi-driver household)
- [ ] **Cloud backup:** Optional sync to external database (AWS S3, GCP, etc.)
