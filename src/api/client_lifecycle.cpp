#include "api/client_lifecycle.h"
#include "client_internal.hpp"

#include <pjsip.h>
#include <memory>

/**
 * The PJSIP endpoint used for managing SIP sessions and communication.
 */
static pjsip_endpoint* globalSipEndpoint;

client_endpoint_t* create_client_endpoint(void) {
    try {
        client_endpoint_t* client = new client_endpoint_t();
        client->configManager = new ConfigManager();
        client->logger = new Logger();
        client->sipClient = std::make_unique<sip::ClientImpl>();
        
        client->logger->log(LogLevel::DEBUG, "client_lifecycle", "Created client endpoint");
        
        return client;
    } catch (...) {
        return nullptr;
    }
}

status_code_t destroy_client_endpoint(client_endpoint_t* client) {
    if (client == nullptr) {
        return STATUS_CODE_ERR_NULL;
    }

    try {
        client->logger->log(LogLevel::DEBUG, "client_lifecycle", "Destroyed client endpoint");
        delete client;
        return STATUS_CODE_OK;
    } catch (...) {
        delete client;
        return STATUS_CODE_ERR_INTERNAL;
    }
}

status_code_t start_client_endpoint(client_endpoint_t* client, const char* cfg_file, bool is_from_path) {
    if (client == nullptr) {
        return STATUS_CODE_ERROR;
    }

    client->logger->log(LogLevel::DEBUG, "client_lifecycle", "Starting client endpoint");
    
    status_code_t status = STATUS_CODE_ERR_NULL;

    if (client->configManager != nullptr) {
        client->logger->log(LogLevel::INFO, "client_lifecycle", "INI configuration has already been loaded");
        status = STATUS_CODE_OK;
    } else {
        client->logger->log(LogLevel::ERROR, "client_lifecycle", "INI configuration has not been loaded yet");
    }

    if (status == STATUS_CODE_OK) {
        client->logger->log(LogLevel::DEBUG, "client_lifecycle", "Configuration file loaded");
        status = client->sipClient->start(client->configManager);
    }
    
    if (status == STATUS_CODE_OK) {
        client->logger->log(LogLevel::INFO, "client_lifecycle", "Starting SIP client");
    } else {
        client->logger->log(LogLevel::ERROR, "client_lifecycle", "Failed to start SIP client");
    }

    return status;    
}

status_code_t stop_client_endpoint(client_endpoint_t* client) {
    if (client == nullptr) {
        return STATUS_CODE_ERROR;
    }

    status_code_t status = client->sipClient->stop();

    if (status == STATUS_CODE_OK) {
        client->logger->log(LogLevel::DEBUG, "client_lifecycle", "Stoping client endpoint");
    } else {
        client->logger->log(LogLevel::ERROR, "client_lifecycle", "Failed stoping client endpoint");
    }

    return status;
}