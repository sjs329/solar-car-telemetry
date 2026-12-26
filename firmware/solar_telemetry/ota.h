#pragma once
#include <Arduino.h>

// Call once after Wi-Fi connects in STATE_PARKED_UPLOAD.
void ota_begin();

// Call repeatedly in a loop during the OTA window; returns true while OTA
// is in progress or the window hasn't expired yet, false when done/timed out.
bool ota_handle();

// Returns true if an OTA update is currently being received.
bool ota_in_progress();

// Human-readable status string for the Status tile ("OTA: Ready",
// "OTA: Receiving 42%", "OTA: Done — rebooting", "OTA: Idle").
const char* ota_status_str();
