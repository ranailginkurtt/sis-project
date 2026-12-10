#pragma once

#include <string>

// Appends one line per event to the log file.
// The file path comes from the LOG_FILE env variable (default: sis.log).
void logEvent(const std::string& level, const std::string& message);
