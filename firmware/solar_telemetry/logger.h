#pragma once

// =============================================================================
// logger.h — LittleFS ring-buffer CSV trip logger
//
// Trip files are stored as /trips/trip_YYYYMMDD_HHMMSS.csv
// Header: ts,speed_mph,ax,ay,az
// Files are deleted after a successful upload.
// =============================================================================

#include <Arduino.h>

/** Mount LittleFS and create /trips directory if needed. */
bool logger_begin();

/**
 * Append one record to the current open trip file.
 * @param ts        Unix timestamp (seconds); use 0 if RTC not available
 * @param speed_mph Vehicle speed in mph
 * @param ax/ay/az  Linear acceleration in m/s²
 */
void logger_record(uint32_t ts, float speed_mph, float ax, float ay, float az);

/**
 * Open a new trip file (closes the current one if open).
 * Called automatically by logger_record() if no file is open.
 * @param trip_id  Optional label baked into the filename (e.g. timestamp string)
 */
void logger_new_trip(const char *trip_id = nullptr);

/** Close (flush) the current open trip file. */
void logger_close_trip();

/** Returns the number of unuploaded trip files in /trips. */
int logger_pending_count();

/**
 * Copies the filename of the next unuploaded trip into `filename`.
 * Returns true if a file was found, false if none pending.
 */
bool logger_get_next(char *filename, size_t len);

/** Delete a trip file after successful upload. */
void logger_mark_uploaded(const char *filename);
