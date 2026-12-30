#pragma once

#include "sip/pool.hpp"

/**
 * @file endpoint.hpp
 * @brief Defines the SIP endpoint structure for managing PJSIP memory pools.  
 */
class Endpoint {
    public:
        /**
         * Creates PJSIP endpoint.
         * @param pool The sip_pool structure to be created.
         * @param endpoint The SIP endpoint.
         * @return PJ_SUCCESS on success, otherwise an error status.
         */
        static pj_status_t create_sip_endpoint(sip_pool_t* pool, pjsip_endpoint** endpoint);

        /**
         * Destroys PJSIP endpoint.
         * @param pool The sip_pool structure to be destroyed.
         * @param endpoint The SIP endpoint.
         * @return PJ_SUCCESS on success, otherwise an error status.
         */
        static pj_status_t destroy_sip_endpoint(sip_pool_t* pool, pjsip_endpoint* endpoint);
};