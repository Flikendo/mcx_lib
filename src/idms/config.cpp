#include "idms/config.hpp"
#include "common/configuration/config_constants.hpp"
#include "helper_tool/ini_helper.hpp"

namespace idms {
    void Config::setOutboundProxyAddress(const std::string& outboundProxyAddress) {
        this->outboundProxyAddress = outboundProxyAddress;
    }

    std::string Config::getOutboundProxyAddress() const {
        return outboundProxyAddress;
    }

    void Config::setUsernameForAuth(const std::string& usernameForAuth) {
        this->usernameForAuth = usernameForAuth;
    }

    std::string Config::getUsernameForAuth() const {
        return usernameForAuth;
    }

    void Config::setPasswordForAuth(const std::string& passwordForAuth) {
        this->passwordForAuth = passwordForAuth;
    }

    std::string Config::getPasswordForAuth() const {
        return passwordForAuth;
    }

    void Config::setIdmsIssuer(const std::string& issuer) {
        this->idmsIssuer = issuer;
    }

    std::string Config::getIdmsIssuer() const {
        return idmsIssuer;
    }

    void Config::setIdmsAuthorizationEndpoint(const std::string& idmsAuthorizationEndpoint) {
        this->idmsAuthorizationEndpoint = idmsAuthorizationEndpoint;
    }

    std::string Config::getIdmsAuthorizationEndpoint() const {
        return idmsAuthorizationEndpoint;
    }

    void Config::setIdmsTokenEndpoint(const std::string& endpoint) {
        this->idmsTokenEndpoint = endpoint;
    }

    std::string Config::getIdmsTokenEndpoint() const {
        return idmsTokenEndpoint;
    }

    void Config::setIdmsRefreshTokenEndpoint(const std::string& idmsRefreshTokenEndpoint) {
        this->idmsRefreshTokenEndpoint = idmsRefreshTokenEndpoint;
    }

    std::string Config::getIdmsRefreshTokenEndpoint() const {
        return idmsRefreshTokenEndpoint;
    }

    void Config::setIdmsRedirectUri(const std::string& uri) {
        this->idmsRedirectUri = uri;
    }

    std::string Config::getIdmsRedirectUri() const {
        return idmsRedirectUri;
    }

    void Config::populateFromIniData(const DefHelper::ConfigMap& iniData, const std::string& sectionName) {
        setOutboundProxyAddress(IniHelper::getStringValue(iniData, sectionName, OUTBOUND_PROXY_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "IDMS - Outbound Proxy Address: " + getOutboundProxyAddress());
        setUsernameForAuth(IniHelper::getStringValue(iniData, sectionName, IDMS_USERNAME_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "IDMS - Username for Auth: " + getUsernameForAuth());
        setPasswordForAuth(IniHelper::getStringValue(iniData, sectionName, IDMS_PASSWORD_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "IDMS - Password loaded");
        setIdmsIssuer(IniHelper::getStringValue(iniData, sectionName, IDMS_ISSUER_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "IDMS - Issuer: " + getIdmsIssuer());
        setIdmsAuthorizationEndpoint(IniHelper::getStringValue(iniData, sectionName, IDMS_AUTHORIZATION_ENDPOINT_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "IDMS - Authorization Endpoint: " + getIdmsAuthorizationEndpoint());
        setIdmsTokenEndpoint(IniHelper::getStringValue(iniData, sectionName, IDMS_TOKEN_ENDPOINT_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "IDMS - Token Endpoint: " + getIdmsTokenEndpoint());
        setIdmsRefreshTokenEndpoint(IniHelper::getStringValue(iniData, sectionName, IDMS_REFRESH_TOKEN_ENDPOINT_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "IDMS - Refresh Token Endpoint: " + getIdmsRefreshTokenEndpoint());
        setIdmsRedirectUri(IniHelper::getStringValue(iniData, sectionName, IDMS_REDIRECT_URI_KEY, logger));
        logger.log(LogCategory::Configuration, LogLevel::DEBUG, "config", "IDMS - Redirect URI: " + getIdmsRedirectUri());
    }

    std::string Config::toString() const {
        return "IdmsConfig{"
               "outboundProxyAddress='" + outboundProxyAddress + '\'' +
               ", usernameForAuth='" + usernameForAuth + '\'' +
               ", passwordForAuth='<redacted>'" +
               ", idmsIssuer='" + idmsIssuer + '\'' +
               ", idmsAuthorizationEndpoint='" + idmsAuthorizationEndpoint + '\'' +
               ", idmsTokenEndpoint='" + idmsTokenEndpoint + '\'' +
               ", idmsRefreshTokenEndpoint='" + idmsRefreshTokenEndpoint + '\'' +
               ", idmsRedirectUri='" + idmsRedirectUri + '\'' +
               '}';
    }
}