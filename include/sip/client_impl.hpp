#pragma once

#include "api/data/types.h"
#include "sip/pool.hpp"
#include "common/configuration/config_manager.hpp"

/**
 * @file client_impl.hpp
 * @brief The ClientImpl class provides an implementation for managing the lifecycle of a SIP client.
 * 
 * The ClientImpl class encapsulates the functionality required to start and stop a SIP client, handling the necessary
 * initialization and cleanup of resources. It interacts with the underlying PJSIP library to manage SIP sessions,
 * connections, and communication with SIP/IMS infrastructure. The class is designed to be used in conjunction with 
 * the Config class, which provides the necessary configuration settings for the client.
 */
namespace sip {
    class ClientImpl {
        private:
            /**
             * Constructs a new ClientImpl object.
             * Does not initialize PJSIP; call start() explicitly.
             */
            ClientImpl(Logger& logger);

            /**
             * Destroys the ClientImpl object.
             * Cleans up resources and shuts down the PJSIP library.
             */ 
            ~ClientImpl();

            /**
             * Deletes the copy constructor and copy assignment operator to prevent copying of the ClientImpl instance.
             * This ensures that only one instance of the ClientImpl class exists at any given time.
             */
            ClientImpl(const ClientImpl&) = delete;

            /**
             * Deletes the move constructor and move assignment operator to prevent moving of the ClientImpl instance.
             * This ensures that only one instance of the ClientImpl class exists at any given time.
             */
            ClientImpl& operator=(const ClientImpl&) = delete;
            
        public:
            /**
             * Retrieves the singleton instance of the ClientImpl class.
             * If the instance does not exist, it will be created.
             * @return Pointer to the singleton ClientImpl instance.
             */
            static ClientImpl& getInstance(Logger& logger);

            /**
             * Starts the SIP client, establishing connections and preparing for communication.
             * @param configManager Configuration manager instance
             * @return STATUS_CODE_OK on success, otherwise an error status.
             */
            status_code_t start(ConfigManager* configManager);

            /**
             * Stops the SIP client, closing connections and cleaning up resources.
             * @return STATUS_CODE_OK on success, otherwise an error status.
             */
            status_code_t stop();


        private:
            /**
             * Logger instance for logging configuration-related messages.
             */
            Logger& logger;

            /**
             * Pointer to the PJSIP caching pool factory and memory pool.
             */
            mcx_pool_t* pool = nullptr;

            /**
             * The PJSIP endpoint used for managing SIP sessions and communication.
             */
            pjsip_endpoint* endpoint = nullptr;
    };
}