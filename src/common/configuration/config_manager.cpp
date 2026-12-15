#include "common/configuration/config_manager.hpp"
#include "common/configuration/config_constants.hpp"
#include "helper_tool/ini_helper.hpp"

#include <stdexcept>
#include <string>

ConfigManager::ConfigManager(Logger& logger) : logger(logger), idmsConfig(logger), sipConfig(logger), mcxConfig(logger) {}

const idms::Config& ConfigManager::getIdmsConfig() const {
    return idmsConfig;
}

const sip::Config& ConfigManager::getSipConfig() const {
    return sipConfig;
}

const mcx::Config& ConfigManager::getMcxConfig() const {
    return mcxConfig;
}

status_code_t ConfigManager::loadConfig(const std::string& config, bool isFromPath) {
    DefHelper::ConfigMap iniData;

    if (isFromPath) {
        iniData = IniHelper::fromFile(config);
    } else {
        iniData = IniHelper::fromBuffer(config);
    }

    if (iniData.empty()) {
        const std::string message = "Failed to read INI file or it was empty: " + config;
        logger.log(LogLevel::ERROR, "config_manager", message);
        
        return STATUS_CODE_ERR_CONFIG;
    }

    idmsConfig.loadFromIniData(iniData, SECTION_NAME_IDENTITY);
    sipConfig.loadFromIniData(iniData, SECTION_NAME_IDENTITY);
    mcxConfig.loadFromIniData(iniData, SECTION_NAME_IDENTITY);

    return STATUS_CODE_OK;
}