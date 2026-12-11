#include "helper_tool/log_helper.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
    void require(bool condition, const std::string& message) {
        if (!condition) {
            throw std::runtime_error(message);
        }
    }
}

int main() {
    Logger logger;
    logger.setMinimumLevel(LogCategory::Configuration, LogLevel::ERROR);
    logger.setMinimumLevel(LogCategory::Sip, LogLevel::DEBUG);
    logger.setMinimumLevel(LogCategory::Mcptt, LogLevel::CRITICAL);

    std::ostringstream captured;
    std::streambuf* originalOutput = std::cout.rdbuf(captured.rdbuf());

    logger.log(LogCategory::Configuration, LogLevel::INFO, "test", "configuration-filtered");
    logger.log(LogCategory::Sip, LogLevel::DEBUG, "test", "sip-debug-visible");
    logger.log(LogCategory::Mcptt, LogLevel::WARNING, "test", "mcptt-filtered");
    logger.log(LogCategory::Mcdata, LogLevel::INFO, "test", "mcdata-default-visible");

    std::cout.rdbuf(originalOutput);

    const std::string output = captured.str();
    require(output.find("configuration-filtered") == std::string::npos,
            "Configuration threshold did not filter INFO");
    require(output.find("sip-debug-visible") != std::string::npos,
            "SIP threshold did not allow DEBUG");
    require(output.find("mcptt-filtered") == std::string::npos,
            "MCPTT threshold did not filter WARNING");
    require(output.find("mcdata-default-visible") != std::string::npos,
            "Changing other categories unexpectedly changed MCDATA threshold");

    return 0;
}
