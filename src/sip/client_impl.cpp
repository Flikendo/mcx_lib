#include "sip/client_impl.hpp"
#include "sip/pool.hpp"
#include "sip/endpoint.hpp"

namespace sip {
    ClientImpl::ClientImpl(Logger& logger) : logger(logger) {};

    ClientImpl::~ClientImpl() {
        stop();
    }

    ClientImpl& ClientImpl::getInstance(Logger& logger) {
        static ClientImpl instance(logger);
        return instance;
    }

    status_code_t ClientImpl::start(ConfigManager* configManager) {
        pj_status_t status = Pool::create_sip_pool(&pool);

        if (status == PJ_SUCCESS) {
            logger.log(LogLevel::DEBUG, "client_impl", "SIP pool has been created");
            
            // TODO: Load configuration file
            configManager->getIdmsConfig();
            configManager->getSipConfig();
            configManager->getMcxConfig();
            
            logger.log(LogLevel::DEBUG, "client_impl", "Configuration has ben loaded");

            configure_pj_logging();
            set_pj_minimum_level(logger.getMinimumLevel(LogCategory::Sip));

            status = Endpoint::create_sip_endpoint(pool, &endpoint);
        }

        if (status == PJ_SUCCESS) {
            logger.log(LogLevel::DEBUG, "client_impl", "SIP endpoint has been created");
            
            return STATUS_CODE_OK;
        } else {
            logger.log(LogLevel::DEBUG, "client_impl", "Client impl could not have been started");
            status = Pool::destroy_sip_pool();
            pool = nullptr;
            
            return STATUS_CODE_ERROR;
        }
    }

    status_code_t ClientImpl::stop() {
        return STATUS_CODE_OK;
    }
}