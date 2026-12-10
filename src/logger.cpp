#include "logger.hpp"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>

void logEvent(const std::string& level, const std::string& message) {
    const char* path = std::getenv("LOG_FILE");
    std::ofstream out((path != nullptr && *path != '\0') ? path : "sis.log", std::ios::app);
    if (!out) {
        return;  // logging must never stop the program
    }
    std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm tm{};
    localtime_r(&now, &tm);
    out << "[" << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << "] [" << level << "] "
        << message << "\n";
}
