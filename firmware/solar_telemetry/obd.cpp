// =============================================================================
// obd.cpp — NimBLE-Arduino Veepeak OBDCheck BLE client implementation
// =============================================================================

#include "obd.h"
#include "config.h"
#include <NimBLEDevice.h>

// ---------------------------------------------------------------------------
// State machine
// ---------------------------------------------------------------------------
enum OBDState {
    OBD_SCAN,
    OBD_CONNECTING,
    OBD_AT_INIT,
    OBD_POLLING,
    OBD_DISCONNECTED
};

static OBDState s_state = OBD_SCAN;
static NimBLEClient *s_client = nullptr;
static NimBLERemoteCharacteristic *s_rx_char = nullptr; // FFF1 notify (adapter → ESP32)
static NimBLERemoteCharacteristic *s_tx_char = nullptr; // FFF2 write  (ESP32 → adapter)

static int   s_speed_kmh  = -1;
static bool  s_connected  = false;

static char  s_rx_buf[64];
static volatile bool s_rx_ready = false;

// AT init state
static uint8_t s_at_step      = 0;
static uint32_t s_at_last_ms  = 0;
static const char *AT_CMDS[]  = { "ATZ\r", "ATE0\r", "ATL0\r", "ATS0\r", "ATSP0\r" };
static const uint16_t AT_DELAYS_MS[] = { 1000, 100, 100, 100, 100 };

// Polling
static uint32_t s_poll_last_ms = 0;
static const uint32_t POLL_INTERVAL_MS = 100; // 10 Hz

// Scanning / reconnect
static uint32_t s_reconnect_ms = 0;
static const uint32_t RECONNECT_DELAY_MS = 3000;

static NimBLEAdvertisedDevice *s_target = nullptr;

// ---------------------------------------------------------------------------
// Notify callback: called on Core 0 BLE task when adapter sends a response
// ---------------------------------------------------------------------------
static void notify_callback(NimBLERemoteCharacteristic *chr,
                             uint8_t *data, size_t length, bool is_notify) {
    if (length == 0) return;
    size_t copy_len = length < sizeof(s_rx_buf) - 1 ? length : sizeof(s_rx_buf) - 1;
    memcpy(s_rx_buf, data, copy_len);
    s_rx_buf[copy_len] = '\0';
    s_rx_ready = true;
}

// ---------------------------------------------------------------------------
// Parse "410DXX" speed response
// Returns km/h, or -1 on parse failure
// ---------------------------------------------------------------------------
static int parse_speed(const char *resp) {
    // Look for "410D" in the response (may have spaces or leading chars)
    const char *p = strstr(resp, "410D");
    if (!p) {
        // Try lowercase
        p = strstr(resp, "410d");
    }
    if (!p) return -1;
    p += 4; // skip "410D"

    // Skip any spaces
    while (*p == ' ') p++;
    if (*p == '\0') return -1;

    // Parse two hex digits
    char hex[3] = { p[0], p[1], '\0' };
    return (int)strtol(hex, nullptr, 16);
}

// ---------------------------------------------------------------------------
// BLE scan callbacks
// ---------------------------------------------------------------------------
class OBDScanCallbacks : public NimBLEScanCallbacks {
    void onResult(const NimBLEAdvertisedDevice *device) override {
        std::string name = device->getName();
        if (name.find("OBDII") != std::string::npos ||
            name.find("Veepeak") != std::string::npos ||
            name.find("OBD") != std::string::npos) {
            Serial.printf("[OBD] Found adapter: %s (%s)\n",
                          name.c_str(), device->getAddress().toString().c_str());
            NimBLEDevice::getScan()->stop();
            s_target = const_cast<NimBLEAdvertisedDevice*>(device);
            s_state  = OBD_CONNECTING;
        }
    }
};

// ---------------------------------------------------------------------------
// Client callbacks (connection events)
// ---------------------------------------------------------------------------
class OBDClientCallbacks : public NimBLEClientCallbacks {
    void onConnect(NimBLEClient *client) override {
        Serial.println("[OBD] BLE connected");
    }

    void onDisconnect(NimBLEClient *client, int reason) override {
        Serial.printf("[OBD] BLE disconnected (reason %d) — will reconnect\n", reason);
        s_connected  = false;
        s_speed_kmh  = -1;
        s_at_step    = 0;
        s_rx_ready   = false;
        s_target     = nullptr;
        s_state      = OBD_DISCONNECTED;
        s_reconnect_ms = millis();
    }
};

// ---------------------------------------------------------------------------
// Send a command to the adapter via FFF2
// ---------------------------------------------------------------------------
static bool obd_send(const char *cmd) {
    if (!s_tx_char) return false;
    return s_tx_char->writeValue((uint8_t*)cmd, strlen(cmd), false);
}

// ---------------------------------------------------------------------------
// Attempt to connect and discover services/characteristics
// ---------------------------------------------------------------------------
static bool do_connect() {
    if (!s_target) return false;

    if (!s_client) {
        s_client = NimBLEDevice::createClient();
        s_client->setClientCallbacks(new OBDClientCallbacks(), true);
        s_client->setConnectionParams(12, 12, 0, 51);
    }

    Serial.printf("[OBD] Connecting to %s...\n",
                  s_target->getAddress().toString().c_str());

    if (!s_client->connect(s_target)) {
        Serial.println("[OBD] Connection failed");
        return false;
    }

    NimBLERemoteService *svc = s_client->getService(OBD_SERVICE_UUID);
    if (!svc) {
        Serial.println("[OBD] FFF0 service not found — wrong device?");
        s_client->disconnect();
        return false;
    }

    s_rx_char = svc->getCharacteristic(OBD_RX_UUID);
    s_tx_char = svc->getCharacteristic(OBD_TX_UUID);

    if (!s_rx_char || !s_tx_char) {
        Serial.println("[OBD] FFF1/FFF2 characteristics not found");
        s_client->disconnect();
        return false;
    }

    if (s_rx_char->canNotify()) {
        s_rx_char->subscribe(true, notify_callback);
        Serial.println("[OBD] Subscribed to FFF1 notifications");
    }

    return true;
}

static bool s_scan_started = false;

// ---------------------------------------------------------------------------
// Public API
// ---------------------------------------------------------------------------

void obd_begin() {
    NimBLEDevice::init("SolarTelemetry");
    NimBLEDevice::setPower(ESP_PWR_LVL_P9);
    Serial.println("[OBD] BLE initialized — starting scan for Veepeak adapter");
    s_state = OBD_SCAN;
}

bool obd_connected() {
    return s_connected;
}

int obd_speed_kmh() {
    return s_speed_kmh;
}

float obd_speed_mph() {
    if (s_speed_kmh < 0) return -1.0f;
    return (float)s_speed_kmh * 0.621371f;
}

void obd_tick() {
    uint32_t now = millis();

    switch (s_state) {
        case OBD_SCAN: {
            if (!s_scan_started) {
                s_scan_started = true;
                NimBLEScan *scan = NimBLEDevice::getScan();
                scan->setScanCallbacks(new OBDScanCallbacks(), false);
                scan->setActiveScan(true);
                scan->setInterval(100);
                scan->setWindow(99);
                scan->start(0, false); // non-blocking continuous scan
                Serial.println("[OBD] BLE scan started");
            }
            // State changed to OBD_CONNECTING by scan callback when device found
            break;
        }

        case OBD_CONNECTING: {
            if (!s_target) {
                s_state = OBD_SCAN;
                break;
            }
            NimBLEDevice::getScan()->stop();
            if (do_connect()) {
                s_at_step    = 0;
                s_at_last_ms = now;
                s_state      = OBD_AT_INIT;
                Serial.println("[OBD] Starting AT init sequence");
                // Send first command immediately
                Serial.printf("[OBD] AT> %s", AT_CMDS[0]);
                obd_send(AT_CMDS[0]);
            } else {
                s_state        = OBD_DISCONNECTED;
                s_reconnect_ms = now;
            }
            break;
        }

        case OBD_AT_INIT: {
            uint32_t wait = AT_DELAYS_MS[s_at_step];
            if (now - s_at_last_ms < wait) break;

            s_at_step++;
            if (s_at_step >= sizeof(AT_CMDS) / sizeof(AT_CMDS[0])) {
                s_connected   = true;
                s_rx_ready    = false;
                s_poll_last_ms = now;
                s_state        = OBD_POLLING;
                Serial.println("[OBD] AT init complete — entering polling mode");
                break;
            }
            Serial.printf("[OBD] AT> %s", AT_CMDS[s_at_step]);
            obd_send(AT_CMDS[s_at_step]);
            s_at_last_ms = now;
            break;
        }

        case OBD_POLLING: {
            // Parse any pending response
            if (s_rx_ready) {
                s_rx_ready = false;
                int spd = parse_speed(s_rx_buf);
                if (spd >= 0) {
                    s_speed_kmh = spd;
                }
            }

            // Send next poll
            if (now - s_poll_last_ms >= POLL_INTERVAL_MS) {
                obd_send("010D1\r");
                s_poll_last_ms = now;
            }
            break;
        }

        case OBD_DISCONNECTED: {
            if (now - s_reconnect_ms >= RECONNECT_DELAY_MS) {
                Serial.println("[OBD] Attempting reconnect — restarting scan");
                s_scan_started = false; // allow scan to restart
                s_state = OBD_SCAN;
                NimBLEScan *scan = NimBLEDevice::getScan();
                scan->start(0, false);
            }
            break;
        }
    }
}
