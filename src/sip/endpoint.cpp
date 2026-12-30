#include "sip/endpoint.hpp"

pj_status_t Endpoint::create_sip_endpoint(sip_pool_t* pool, pjsip_endpoint** endpoint) {
    pj_status_t status = PJ_EUNKNOWN;

    if (pool == nullptr) {
        PJ_LOG(4, ("endpoint", "MCX pool is null"));
    }
    
    status = pjsip_endpt_create(&pool->pool_factory.factory, pj_gethostname()->ptr, endpoint);
    if (status == PJ_SUCCESS) {
        PJ_LOG(3, ("endpoint", "SIP endpoint has been created"));
    }

    return status;    
}

pj_status_t Endpoint::destroy_sip_endpoint(sip_pool_t* pool, pjsip_endpoint* endpoint) {
    if (pool == nullptr || endpoint == nullptr) {
        return PJ_SUCCESS;
    }

    pjsip_endpt_destroy(endpoint);
    return PJ_SUCCESS;
}