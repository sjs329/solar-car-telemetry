#include "ota.h"
#include "config.h"
#include <ArduinoOTA.h>

static bool    _in_progress  = false;
static bool    _done         = false;
static uint8_t _progress     = 0;
static uint32_t _window_start = 0;
static char    _status[48]   = "OTA: Idle";

void ota_begin() {
    _in_progress  = false;
    _done         = false;
    _progress     = 0;
    _window_start = millis();
    snprintf(_status, sizeof(_status), "OTA: Ready (%ds window)", OTA_WINDOW_SEC);

    ArduinoOTA.setHostname(OTA_HOSTNAME);
    ArduinoOTA.setPassword(OTA_PASSWORD);
    ArduinoOTA.setPort(OTA_PORT);

    ArduinoOTA.onStart([]() {
        _in_progress = true;
        _progress = 0;
        snprintf(_status, sizeof(_status), "OTA: Starting...");
        Serial.println("[OTA] Update started");
    });

    ArduinoOTA.onProgress([](unsigned int done, unsigned int total) {
        _progress = (uint8_t)((done * 100) / total);
        snprintf(_status, sizeof(_status), "OTA: Receiving %u%%", _progress);
    });

    ArduinoOTA.onEnd([]() {
        _done = true;
        _in_progress = false;
        snprintf(_status, sizeof(_status), "OTA: Done \xe2\x80\x94 rebooting");
        Serial.println("[OTA] Update complete — rebooting");
    });

    ArduinoOTA.onError([](ota_error_t error) {
        _in_progress = false;
        const char* msg = "unknown";
        if      (error == OTA_AUTH_ERROR)    msg = "auth failed";
        else if (error == OTA_BEGIN_ERROR)   msg = "begin failed";
        else if (error == OTA_CONNECT_ERROR) msg = "connect failed";
        else if (error == OTA_RECEIVE_ERROR) msg = "receive error";
        else if (error == OTA_END_ERROR)     msg = "end error";
        snprintf(_status, sizeof(_status), "OTA: Error (%s)", msg);
        Serial.printf("[OTA] Error: %s\n", msg);
    });

    ArduinoOTA.begin();
    Serial.printf("[OTA] Ready — hostname: %s.local  port: %d\n",
                  OTA_HOSTNAME, OTA_PORT);
}

bool ota_handle() {
    ArduinoOTA.handle();
    if (_done) return false;  // reboot imminent
    if (_in_progress) return true;  // keep going
    uint32_t elapsed = (millis() - _window_start) / 1000;
    if (elapsed >= OTA_WINDOW_SEC) {
        snprintf(_status, sizeof(_status), "OTA: Window expired");
        return false;  // time's up
    }
    // Update countdown in status string
    snprintf(_status, sizeof(_status), "OTA: Ready (%lus left)",
             (unsigned long)(OTA_WINDOW_SEC - elapsed));
    return true;
}

bool ota_in_progress() { return _in_progress; }
const char* ota_status_str() { return _status; }
