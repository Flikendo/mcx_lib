#include "sip/pool.hpp"

static sip_pool_t g_pool;  // Global instance of sip_pool_t

pj_status_t Pool::create_sip_pool(sip_pool_t** pool) {
    if (g_pool.pool != NULL) {
        *pool = &g_pool;

        return PJ_SUCCESS;
    }
    
    pj_status_t status = pj_init();

    if (status == PJ_SUCCESS)
        status = pjlib_util_init();

    if (status == PJ_SUCCESS)
        configure_pj_logging();

    if (status == PJ_SUCCESS) {
        pj_caching_pool_init(&g_pool.pool_factory, &pj_pool_factory_default_policy, 0);
        g_pool.pool_factory_initialized = true;
    }

    if (status == PJ_SUCCESS)
        g_pool.pool = pj_pool_create(&g_pool.pool_factory.factory, "sip_global_pool", 4096, 1024, NULL);

    if (g_pool.pool == NULL)
        status = PJ_ENOMEM;

    if (status != PJ_SUCCESS && g_pool.pool) {
        pj_pool_release(g_pool.pool);
        g_pool.pool = nullptr;
     
        if (g_pool.pool_factory_initialized) {
            pj_caching_pool_destroy(&g_pool.pool_factory);
            g_pool.pool_factory_initialized = false;
        }
    }

    if (status == PJ_SUCCESS) {
        *pool = &g_pool;
        PJ_LOG(3, ("pool", "SIP pool has been created"));   
    }

    return status;
}

pj_status_t Pool::destroy_sip_pool() {
    if (g_pool.pool) {
        pj_pool_release(g_pool.pool);
    }

    g_pool.pool = nullptr;

    if (g_pool.pool_factory_initialized) {
        pj_caching_pool_destroy(&g_pool.pool_factory);
        g_pool.pool_factory_initialized = false;
    }
    
    PJ_LOG(3, ("pool", "SIP pool has been destroyed")); 
    return PJ_SUCCESS;
}
