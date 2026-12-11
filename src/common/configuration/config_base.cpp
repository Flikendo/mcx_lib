#include "common/configuration/config_base.hpp"
#include "common/configuration/config_constants.hpp"
#include "helper_tool/ini_helper.hpp"
#include "helper_tool/log_helper.hpp"

#include <stdexcept>

void ConfigBase::loadFromIniData(const DefHelper::ConfigMap& iniData, const std::string& sectionName) {
    if (iniData.empty()) {
        const std::string message = "Cannot populate configuration from empty INI data";
        logger.log(LogLevel::ERROR, "config_base", message);
        throw std::runtime_error(message);
    }

    if (iniData.find(sectionName) == iniData.end()) {
        const std::string message = "INI section not found: " + sectionName;
        logger.log(LogLevel::ERROR, "config_base", message);
        throw std::runtime_error(message);
    }
    
    configureMinimumLogLevel(iniData);
    populateFromIniData(iniData, sectionName);
}

void ConfigBase::configureMinimumLogLevel(const DefHelper::ConfigMap& iniData) {
    const auto setMinimumLevel = [this, &iniData](LogCategory category, const char* key) {
        const std::string value = IniHelper::getStringValue(iniData, SECTION_NAME_LOG, key, logger);
        logger.setMinimumLevel(category, Logger::parseLogLevel(value));
    };

    setMinimumLevel(LogCategory::Configuration, LOG_MINIMUM_CONFIG);
    setMinimumLevel(LogCategory::Sip, LOG_MINIMUM_SIP);
    setMinimumLevel(LogCategory::Mcptt, LOG_MINIMUM_MCPTT);
    setMinimumLevel(LogCategory::Mcdata, LOG_MINIMUM_MCDATA);
    setMinimumLevel(LogCategory::Mcvideo, LOG_MINIMUM_MCVIDEO);
}
