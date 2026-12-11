#include "sip/config.hpp"
#include "helper_tool/ini_helper.hpp"
#include "common/configuration/config_constants.hpp"

#include <stdexcept>

namespace sip {
    void Config::setImpiUsername(const std::string& impiUsername) {
        this->impiUsername = impiUsername;
    }

    std::string Config::getImpiUsername() const {
        return this->impiUsername;
    }

    void Config::setImpuUsername(const std::string& impuUsername) {
        this->impuUsername = impuUsername;
    }

    std::string Config::getImpuUsername() const {
        return this->impuUsername;
    }

    void Config::setPassword(const std::string& password) {
        this->password = password;
    }

    std::string Config::getPassword() const {
        return this->password;
    }

    void Config::setTransportProtocol(Protocol protocol) {
        this->transportProtocol = protocol;
    }

    Protocol Config::getTransportProtocol() const {
        return this->transportProtocol;
    }

    void Config::populateFromIniData(const DefHelper::ConfigMap& iniData, const std::string& sectionName) {
        setImpiUsername(IniHelper::getStringValue(iniData, sectionName, SIP_IMPI_USERNAME_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "SIP - IMPI Username: " + getImpiUsername());
        setImpuUsername(IniHelper::getStringValue(iniData, sectionName, SIP_IMPU_USERNAME_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "SIP - IMPU Username: " + getImpuUsername());
        setPassword(IniHelper::getStringValue(iniData, sectionName, SIP_PASSWORD_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "SIP - Password loaded");

        const auto protocolStr = IniHelper::getStringValue(iniData, sectionName, SIP_TRANSPORT_PROTOCOL_KEY, logger);
        if (protocolStr == "0") {
            setTransportProtocol(Protocol::UDP);
            logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "SIP - Transport Protocol: UDP");
        } else if (protocolStr == "1") {
            setTransportProtocol(Protocol::TCP);
            logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "SIP - Transport Protocol: TCP");
        } else if (protocolStr == "2") {
            setTransportProtocol(Protocol::TLS);
            logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "SIP - Transport Protocol: TLS");
        } else {
            const std::string message = "Invalid SIP transport protocol: " + protocolStr;
            logger.log(LogCategory::Configuration, LogLevel::ERROR, "config", message);
            throw std::invalid_argument(message);
        }
    }

    std::string Config::toString() const {
        return "SipConfig{"
               "impiUsername='" + impiUsername + '\'' +
               ", impuUsername='" + impuUsername + '\'' +
               ", password='<redacted>'" +
               ", transportProtocol=" + std::to_string(static_cast<int>(transportProtocol)) +
               '}';
    }
}