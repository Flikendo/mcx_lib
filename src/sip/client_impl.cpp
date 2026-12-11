#include "sip/client_impl.hpp"
#include "sip/pool.hpp"
#include "sip/endpoint.hpp"

namespace sip {
    ClientImpl::ClientImpl() = default;

    ClientImpl::~ClientImpl() {
        stop();
    }

    ClientImpl* ClientImpl::getInstance() {
        static ClientImpl instance;
        return &instance;
    }

    status_code_t ClientImpl::start(ConfigManager* configManager) {
        pj_status_t status = Pool::create_mcx_pool(&pool);

        if (status == PJ_SUCCESS) {
            // TODO: Load configuration file
            configManager->getIdmsConfig();
            configManager->getSipConfig();
            configManager->getMcxConfig();
            
        }
            
        status = Endpoint::create_mcx_endpoint(pool, endpoint);

        if (status == PJ_SUCCESS) {
            PJ_LOG(3, ("client_impl", "Client impl could not have been started")); 
        }

        status = Pool::destroy_mcx_pool();
        pool = nullptr;

        PJ_LOG(1, ("client_impl", "Client impl could not have been started")); 
        return STATUS_CODE_ERROR;
    }

    status_code_t ClientImpl::stop() {
        return STATUS_CODE_OK;
    }
}