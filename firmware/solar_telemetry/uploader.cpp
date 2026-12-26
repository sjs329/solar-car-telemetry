// =============================================================================
// uploader.cpp — Wi-Fi + HTTP POST to Home Assistant
// =============================================================================

#include "uploader.h"
#include "config.h"
#include "logger.h"
#include "ota.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <LittleFS.h>
#include <ArduinoJson.h>

// ---------------------------------------------------------------------------
// Connect to Wi-Fi with timeout. Returns true on success.
// ---------------------------------------------------------------------------
static bool wifi_connect() {
    if (WiFi.isConnected()) return true;

    Serial.printf("[Uploader] Connecting to Wi-Fi: %s\n", WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    uint32_t start = millis();
    while (!WiFi.isConnected()) {
        if (millis() - start > (uint32_t)UPLOAD_WIFI_TIMEOUT_SEC * 1000) {
            Serial.println("[Uploader] Wi-Fi connection timed out");
            WiFi.disconnect(true);
            return false;
        }
        delay(500);
        Serial.print(".");
    }
    Serial.printf("\n[Uploader] Wi-Fi connected: %s\n", WiFi.localIP().toString().c_str());
    return true;
}

// ---------------------------------------------------------------------------
// Parse CSV file into ArduinoJson array and POST
// ---------------------------------------------------------------------------
bool uploader_send(const char *filename) {
    File f = LittleFS.open(filename, FILE_READ);
    if (!f) {
        Serial.printf("[Uploader] Cannot open %s\n", filename);
        return false;
    }

    // Parse CSV into a JSON document
    // Max file size we can handle: limited by PSRAM heap
    // Use streaming: build JSON manually to avoid huge memory allocation
    String json_body;
    json_body.reserve(4096);

    // Extract just the base filename for the payload
    const char *basename = strrchr(filename, '/');
    basename = basename ? basename + 1 : filename;

    json_body += "{\"vehicle\":\"unknown\",\"trip_file\":\"";
    json_body += basename;
    json_body += "\",\"records\":[";

    // Skip header line
    String header = f.readStringUntil('\n');
    (void)header;

    int record_count = 0;
    bool first = true;
    while (f.available()) {
        String line = f.readStringUntil('\n');
        line.trim();
        if (line.length() == 0) continue;

        // Parse CSV: ts,speed_mph,ax,ay,az
        int pos = 0;
        auto next_field = [&]() -> String {
            int comma = line.indexOf(',', pos);
            String field;
            if (comma < 0) {
                field = line.substring(pos);
                pos = line.length();
            } else {
                field = line.substring(pos, comma);
                pos = comma + 1;
            }
            return field;
        };

        String ts_s       = next_field();
        String speed_s    = next_field();
        String ax_s       = next_field();
        String ay_s       = next_field();
        String az_s       = next_field();

        if (!first) json_body += ",";
        first = false;

        json_body += "{\"ts\":";
        json_body += ts_s;
        json_body += ",\"speed_mph\":";
        json_body += speed_s;
        json_body += ",\"ax\":";
        json_body += ax_s;
        json_body += ",\"ay\":";
        json_body += ay_s;
        json_body += ",\"az\":";
        json_body += az_s;
        json_body += "}";

        record_count++;

        // Safety: cap at 1000 records per upload to avoid OOM
        if (record_count >= 1000) break;
    }
    f.close();

    json_body += "],\"record_count\":";
    json_body += record_count;
    json_body += "}";

    // POST to Home Assistant
    HTTPClient http;
    http.begin(HA_WEBHOOK_URL);
    http.addHeader("Content-Type", "application/json");
    http.setTimeout(10000);

    Serial.printf("[Uploader] POSTing %s (%d records, %u bytes) to %s\n",
                  basename, record_count, json_body.length(), HA_WEBHOOK_URL);

    int code = http.POST(json_body);
    http.end();

    if (code == 200 || code == 201 || code == 204) {
        Serial.printf("[Uploader] Upload OK (HTTP %d)\n", code);
        return true;
    } else {
        Serial.printf("[Uploader] Upload FAILED (HTTP %d)\n", code);
        return false;
    }
}

void uploader_run() {
    Serial.println("[Uploader] Starting upload run");

    int pending = logger_pending_count();
    if (pending == 0) {
        Serial.println("[Uploader] No pending files");
        return;
    }

    if (!wifi_connect()) {
        Serial.println("[Uploader] Cannot upload — no Wi-Fi");
        return;
    }

    char filename[64];
    int uploaded = 0;
    while (logger_get_next(filename, sizeof(filename))) {
        if (uploader_send(filename)) {
            logger_mark_uploaded(filename);
            uploaded++;
        } else {
            Serial.printf("[Uploader] Skipping %s after failure\n", filename);
            break; // Don't retry on this run; will retry next parked state
        }
    }

    Serial.printf("[Uploader] Upload run complete: %d/%d files\n", uploaded, pending);

    // Open OTA window after upload
    if (WiFi.isConnected()) {
        ota_begin();
        while (ota_handle()) {
            delay(10);
        }
    }

    WiFi.disconnect(true);
}
