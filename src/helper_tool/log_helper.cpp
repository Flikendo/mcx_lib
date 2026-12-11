#include "helper_tool/log_helper.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

Logger::Logger(const std::string& filename) {
    logFile.open(filename, std::ios::app);
    if (!logFile.is_open()) {
        std::cerr << "Error opening log file." << std::endl;
    }
}

void Logger::setMinimumLogLevel(LogLevel level) {
    minimumLogLevelStorage() = level;
}

LogLevel Logger::parseLogLevel(const std::string& name) {
    if (name == "DEBUG") return DEBUG;
    if (name == "INFO") return INFO;
    if (name == "WARNING") return WARNING;
    if (name == "ERROR") return ERROR;
    if (name == "CRITICAL") return CRITICAL;

    throw std::invalid_argument("Invalid log level '" + name + "'. Expected DEBUG, INFO, WARNING, ERROR, or CRITICAL.");
}

void Logger::log(LogLevel level, const std::string& clazz, const std::string& message) {
    std::lock_guard<std::mutex> lock(mutex);
    
    if (level < getMinimumLogLevel()) {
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

LogLevel Logger::getMinimumLogLevel() {
    return minimumLogLevelStorage();
}

LogLevel& Logger::minimumLogLevelStorage() {
    static LogLevel level = INFO;
    return level;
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