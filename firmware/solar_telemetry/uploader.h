#pragma once

// =============================================================================
// uploader.h — Wi-Fi + HTTP POST trip files to Home Assistant webhook
// =============================================================================

#include <Arduino.h>

/**
 * Connect to Wi-Fi, POST all pending trip files to HA_WEBHOOK_URL as JSON,
 * delete each file on success, then disconnect.
 * Blocks until all uploads complete or UPLOAD_WIFI_TIMEOUT_SEC is exceeded.
 */
void uploader_run();

/**
 * Upload a single trip file.
 * Returns true if the server responded with HTTP 200/201/204.
 */
bool uploader_send(const char *filename);
