#pragma once

#include "helper_tool/log_pj_wrapper.h"

#include <array>
#include <cstddef>
#include <fstream>
#include <mutex>
#include <string>
#include <pjlib.h>

enum class LogCategory {
    Configuration,
    Sip,
    Mcptt,
    Mcdata,
    Mcvideo,
    Count
};

class Logger {
    public:
        /**
         * Default constructor: Initializes the logger without a log file.
         * Log messages will only be output to the console.
         */
        Logger() = default;

        /**
         * Constructor: Initializes the logger with a specified log file name.
         * @param filename The name of the log file to write log messages to.
         */
        Logger(const std::string& filename);

        /**
         * Sets the minimum log level for a logging category.
         * @param category The category to configure.
         * @param level The minimum log level to display.
         */
        void setMinimumLevel(LogCategory category, LogLevel level);

        /**
         * Gets the minimum log level for a logging category.
         * @param category The category to query.
         * @return The minimum log level for the specified category.
         */
        LogLevel getMinimumLevel(LogCategory category);

        /**
         * Parses a string representation of a log level and returns the corresponding LogLevel enum value.
         * @param logLevel The string representation of the log level (e.g., "DEBUG", "INFO", "WARNING", "ERROR", "CRITICAL").
         * @return The corresponding LogLevel enum value.
         */
        static LogLevel parseLogLevel(const std::string& logLevel);

        /**
         * Logs a message with the specified log level.
         * @param level The log level of the message.
         */
        void log(LogLevel level, const std::string& clazz, const std::string& message);

        /**
         * Logs a message using the configured threshold for its category.
         * @param category The category of the log message.
         * @param level The log level of the message.
         * @param clazz The class or module name associated with the log message.
         * @param message The log message to output.
         */
        void log(LogCategory category, LogLevel level, const std::string& clazz, const std::string& message);

    private:
        /**
         * Converts a LogLevel enum value to its string representation.
         * @param level The LogLevel enum value to convert.
         * @return The string representation of the log level.
         */
        std::string levelToString(LogLevel level);

        /**
         * The file stream for the log file.
         */
        std::ofstream logFile;

        /**
         * An array storing the minimum log level for each logging category.
         * The index corresponds to the LogCategory enum values.
         */
        std::array<LogLevel, static_cast<std::size_t>(LogCategory::Count)> minimumLevels{
            TRACE, TRACE, TRACE, TRACE, TRACE
        };

        /**
         * Mutex for thread-safe logging.
         */
        std::mutex mutex;
};