#include "helper_tool/log_helper.hpp"
#include "helper_tool/log_pj_wrapper.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::array<LogLevel, static_cast<std::size_t>(LogCategory::Count)> minimumLevels{
    TRACE, TRACE, TRACE, TRACE, TRACE
};

Logger::Logger(const std::string& filename) {
    logFile.open(filename, std::ios::app);
    if (!logFile.is_open()) {
        std::cerr << "Error opening log file." << std::endl;
    }
}

void Logger::setMinimumLevel(LogCategory category, LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex);
    minimumLevels.at(static_cast<std::size_t>(category)) = level;
}

LogLevel Logger::getMinimumLevel(LogCategory category) {
    std::lock_guard<std::mutex> lock(mutex);
    return minimumLevels.at(static_cast<std::size_t>(category));
}

LogLevel Logger::parseLogLevel(const std::string& logLevel) {
    if (logLevel == "DEBUG") return DEBUG;
    if (logLevel == "INFO") return INFO;
    if (logLevel == "WARNING") return WARNING;
    if (logLevel == "ERROR") return ERROR;
    if (logLevel == "CRITICAL") return CRITICAL;

    throw std::invalid_argument("Invalid log level '" + logLevel + "'. Expected DEBUG, INFO, WARNING, ERROR, or CRITICAL.");
}

void Logger::log(LogLevel level, const std::string& clazz, const std::string& message) {
    log(LogCategory::Configuration, level, clazz, message);
}

void Logger::log(LogCategory category, LogLevel level, const std::string& clazz, const std::string& message) {
    std::lock_guard<std::mutex> lock(mutex);
    
    if (level < minimumLevels.at(static_cast<std::size_t>(category))) {
        return;
    }

    // Get current timestamp
    const auto now = std::chrono::system_clock::now();
    const auto seconds = std::chrono::floor<std::chrono::seconds>(now);
    const auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(now - seconds).count();
    const std::time_t time = std::chrono::system_clock::to_time_t(seconds);
    std::tm timeinfo{};
    localtime_r(&time, &timeinfo); // POSIX, including Linux/WSL

    // Create log entry
    std::ostringstream logEntry;
    logEntry << std::put_time(&timeinfo, "%Y-%m-%d %H:%M:%S") << '.' << std::setfill('0') << std::setw(3) << millis << ' ' << levelToString(level) << ' ';
    if (level == LogLevel::DEBUG) {
        logEntry << clazz << " - ";
    }
    logEntry << message << '\n';
    const std::string entry = logEntry.str();

    // Output to console
    std::cout << entry;

    // Output to log file
    if (logFile.is_open()) {
        logFile << entry;
        logFile.flush(); // Ensure immediate write to file
    }
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
    case DEBUG:
        return "[DEBUG]";
    case INFO:
        return "[INFO]";
    case WARNING:
        return "[WARNING]";
    case ERROR:
        return "[ERROR]";
    case CRITICAL:
        return "[CRITICAL]";
    default:
        return "[UNKNOWN]";
    }
}