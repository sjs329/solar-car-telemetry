// =============================================================================
// logger.cpp — LittleFS CSV trip logging
// =============================================================================

#include "logger.h"
#include <LittleFS.h>

static File     s_current_file;
static bool     s_fs_ok       = false;
static bool     s_trip_open   = false;
static char     s_current_path[64] = "";

bool logger_begin() {
    if (!LittleFS.begin(true)) {  // true = format on failure
        Serial.println("[Logger] LittleFS mount FAILED");
        s_fs_ok = false;
        return false;
    }
    s_fs_ok = true;

    // Create /trips directory if absent
    if (!LittleFS.exists("/trips")) {
        LittleFS.mkdir("/trips");
    }

    Serial.printf("[Logger] LittleFS mounted. Pending trip files: %d\n",
                  logger_pending_count());
    return true;
}

void logger_new_trip(const char *trip_id) {
    if (!s_fs_ok) return;
    if (s_trip_open) logger_close_trip();

    char name[32];
    if (trip_id && trip_id[0]) {
        snprintf(name, sizeof(name), "%s", trip_id);
    } else {
        // Fallback: use millis-based ID if no RTC
        snprintf(name, sizeof(name), "%lu", (unsigned long)millis());
    }

    snprintf(s_current_path, sizeof(s_current_path), "/trips/trip_%s.csv", name);
    s_current_file = LittleFS.open(s_current_path, FILE_WRITE);
    if (!s_current_file) {
        Serial.printf("[Logger] Failed to create %s\n", s_current_path);
        return;
    }

    s_current_file.println("ts,speed_mph,ax,ay,az");
    s_trip_open = true;
    Serial.printf("[Logger] New trip: %s\n", s_current_path);
}

void logger_close_trip() {
    if (s_trip_open && s_current_file) {
        s_current_file.flush();
        s_current_file.close();
        Serial.printf("[Logger] Trip closed: %s\n", s_current_path);
    }
    s_trip_open = false;
    s_current_path[0] = '\0';
}

void logger_record(uint32_t ts, float speed_mph, float ax, float ay, float az) {
    if (!s_fs_ok) return;
    if (!s_trip_open) {
        // Auto-open with timestamp-based name
        char trip_id[20];
        snprintf(trip_id, sizeof(trip_id), "%lu", (unsigned long)ts ? ts : millis() / 1000);
        logger_new_trip(trip_id);
    }
    if (!s_current_file) return;

    // Format: ts,speed_mph,ax,ay,az
    char line[80];
    snprintf(line, sizeof(line), "%lu,%.2f,%.3f,%.3f,%.3f",
             (unsigned long)ts, speed_mph, ax, ay, az);
    s_current_file.println(line);
}

int logger_pending_count() {
    if (!s_fs_ok) return 0;

    // Close current trip before counting so it's visible
    int count = 0;
    File dir = LittleFS.open("/trips");
    if (!dir) return 0;

    File f = dir.openNextFile();
    while (f) {
        if (!f.isDirectory()) count++;
        f = dir.openNextFile();
    }
    return count;
}

bool logger_get_next(char *filename, size_t len) {
    if (!s_fs_ok) return false;

    File dir = LittleFS.open("/trips");
    if (!dir) return false;

    File f = dir.openNextFile();
    while (f) {
        if (!f.isDirectory()) {
            const char *name = f.name();
            // f.name() on ESP32 LittleFS returns basename; prepend path
            if (name[0] == '/') {
                snprintf(filename, len, "%s", name);
            } else {
                snprintf(filename, len, "/trips/%s", name);
            }
            return true;
        }
        f = dir.openNextFile();
    }
    return false;
}

void logger_mark_uploaded(const char *filename) {
    if (!s_fs_ok) return;
    if (LittleFS.remove(filename)) {
        Serial.printf("[Logger] Deleted (uploaded): %s\n", filename);
    } else {
        Serial.printf("[Logger] Failed to delete: %s\n", filename);
    }
}
