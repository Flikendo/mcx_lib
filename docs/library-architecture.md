# MCX library architecture

These diagrams describe the current implementation: the public C API and its
C++ implementation, configuration loading, logging, and the SIP/PJSIP startup
path. Mermaid diagrams render in GitHub and compatible Markdown viewers.

## Class and component diagram

```mermaid
classDiagram
    direction LR

    class ClientApi {
        <<C API functions>>
        +create_client_endpoint()
        +loadIniFile(client, config, isFromPath)
        +start_client_endpoint(client)
        +stop_client_endpoint(client)
        +destroy_client_endpoint(client)
    }

    class client_endpoint {
        <<internal struct, opaque in C API as client_endpoint_t>>
        +Logger* logger
        +ConfigManager* configManager
        +ClientImpl* sipClient
    }

    class Logger {
        +setMinimumLevel(category, level)
        +parseLogLevel(text) LogLevel
        +log(category, level, source, message)
        -ofstream logFile
        -mutex mutex
    }

    class MinimumLevels {
        <<shared threshold table>>
    }

    class ConfigManager {
        +loadConfig(config, isFromPath) status_code_t
        +getIdmsConfig() idms::Config
        +getSipConfig() sip::Config
        +getMcxConfig() mcx::Config
        -Logger& logger
    }

    class ConfigBase {
        <<abstract>>
        +loadFromIniData(iniData, sectionName)
        #populateFromIniData(iniData, sectionName)*
        #configureMinimumLogLevel(iniData)
        #Logger& logger
    }

    class IdmsConfig {
        +populateFromIniData(...)
        -identity and IDMS settings
    }

    class SipConfig {
        +populateFromIniData(...)
        -IMPI, IMPU, password
        -transportProtocol
    }

    class McxConfig {
        +populateFromIniData(...)
        -client identity and credentials
        -tokens, expiry, scope
    }

    class IniHelper {
        <<static helpers>>
        +fromFile(path) ConfigMap
        +fromBuffer(text) ConfigMap
        +getStringValue(data, section, key, logger) string
        +getValue~T~(data, section, key, logger) T
    }

    class DefHelper {
        <<type holder>>
        ConfigMap
    }

    class LogLevel {
        <<enumeration>>
        TRACE
        DEBUG
        INFO
        WARNING
        ERROR
        CRITICAL
    }

    class LogCategory {
        <<enumeration>>
        Configuration
        Sip
        Mcptt
        Mcdata
        Mcvideo
    }

    class Protocol {
        <<enumeration>>
        UDP
        TCP
        TLS
    }

    class ClientImpl {
        +start(configManager) status_code_t
        +stop() status_code_t
        -Logger& logger
        -sip_pool_t* pool
        -pjsip_endpoint* endpoint
    }

    class Pool {
        <<static operations>>
        +create_sip_pool(pool) pj_status_t
        +destroy_sip_pool() pj_status_t
    }

    class SipPool {
        <<C struct>>
        +pj_caching_pool pool_factory
        +pj_pool_t* pool
        +bool pool_factory_initialized
    }

    class Endpoint {
        <<static operations>>
        +create_sip_endpoint(pool, endpoint) pj_status_t
        +destroy_sip_endpoint(pool, endpoint) pj_status_t
    }

    class PjLogWrapper {
        <<C functions>>
        +configure_pj_logging()
        +set_pj_minimum_level(level)
    }

    class PJSIP {
        <<external library>>
        pj_init and pjlib_util_init
        pool and endpoint APIs
        logging APIs
    }

    ClientApi ..> client_endpoint : creates and manages
    client_endpoint --> Logger
    client_endpoint --> ConfigManager
    client_endpoint --> ClientImpl

    ConfigManager --> Logger
    ConfigManager *-- IdmsConfig
    ConfigManager *-- SipConfig
    ConfigManager *-- McxConfig
    ConfigBase <|-- IdmsConfig
    ConfigBase <|-- SipConfig
    ConfigBase <|-- McxConfig
    ConfigBase --> Logger
    ConfigBase ..> IniHelper : parses values and log settings
    ConfigManager ..> IniHelper : reads file or buffer
    IniHelper ..> DefHelper : returns ConfigMap
    IniHelper ..> Logger : lookup diagnostics

    Logger --> MinimumLevels : reads and updates
    MinimumLevels ..> LogCategory
    MinimumLevels ..> LogLevel
    Logger ..> LogCategory
    Logger ..> LogLevel
    SipConfig ..> Protocol

    ClientImpl --> Logger
    ClientImpl ..> ConfigManager : uses loaded configuration
    ClientImpl ..> Pool
    ClientImpl ..> Endpoint
    Pool *-- SipPool
    Endpoint ..> SipPool
    Pool ..> PjLogWrapper
    PjLogWrapper ..> LogLevel
    Pool ..> PJSIP
    Endpoint ..> PJSIP
    PjLogWrapper ..> PJSIP
```

`ClientApi` groups the free functions declared in `api/client_lifecycle.h` and
`api/client_config.h`; it is not a C++ class. The public C API exposes an opaque
`client_endpoint_t` handle. `ClientImpl` is a process-wide singleton in the
current implementation.

## Configuration and startup sequence

```mermaid
sequenceDiagram
    autonumber
    actor App as Application
    participant API as C API
    participant Client as client_endpoint
    participant CM as ConfigManager
    participant IH as IniHelper
    participant CFG as ConfigBase / IDMS, SIP, MCX configs
    participant LOG as Logger
    participant CI as sip::ClientImpl
    participant Pool as Pool
    participant PJ as PJSIP
    participant Wrap as PJSIP log wrapper
    participant EP as Endpoint

    App->>API: create_client_endpoint()
    API->>LOG: construct Logger
    API->>CM: construct ConfigManager(logger)
    CM->>CFG: construct IDMS, SIP, and MCX configs
    API->>CI: getInstance(logger)
    API-->>App: client_endpoint_t*

    App->>API: loadIniFile(handle, config, isFromPath)
    API->>CM: loadConfig(config, isFromPath)
    alt config is a path
        CM->>IH: fromFile(path)
    else config is text
        CM->>IH: fromBuffer(text)
    end
    IH-->>CM: ConfigMap
    alt ConfigMap is empty
        CM-->>API: STATUS_CODE_ERR_CONFIG
        API-->>App: error status
    else ConfigMap is non-empty
        loop IDMS, SIP, and MCX configuration objects
            CM->>CFG: loadFromIniData(data, IDENTITY)
            CFG->>IH: getStringValue(data, LOG, log_minimum_*)
            IH-->>CFG: configured level text
            CFG->>LOG: parseLogLevel(text)
            CFG->>LOG: setMinimumLevel(category, level)
            CFG->>CFG: populateFromIniData(data, IDENTITY)
        end
        CM-->>API: STATUS_CODE_OK
        API-->>App: STATUS_CODE_OK
    end

    Note over App,CI: The intended usage loads configuration before starting the client.
    App->>API: start_client_endpoint(handle)
    API->>CI: start(configManager)
    CI->>Pool: create_sip_pool(&pool)
    Pool->>PJ: pj_init()
    Pool->>PJ: pjlib_util_init()
    opt initialization succeeded
        Pool->>Wrap: configure_pj_logging()
        Wrap->>PJ: install log writer and decorations
    end
    Pool->>Wrap: set_pj_minimum_level(SIP threshold)
    Wrap->>PJ: set PJSIP log level
    opt initialization succeeded
        Pool->>PJ: initialize caching pool and create pool
    end
    PJ-->>Pool: status and pool
    Pool-->>CI: status and pool
    alt pool creation succeeded
        CI->>CM: getIdmsConfig(), getSipConfig(), getMcxConfig()
        Note over CI,CM: The current start path fetches these objects, but endpoint creation does not yet consume their values.
        CI->>EP: create_sip_endpoint(pool, &endpoint)
        EP->>PJ: pjsip_endpt_create(...)
        PJ-->>EP: status
        EP-->>CI: status
        CI-->>API: STATUS_CODE_OK or error status
    else pool creation failed
        CI-->>API: error status
    end
    API-->>App: status

    opt caller requests stop
        App->>API: stop_client_endpoint(handle)
        API->>CI: stop()
        Note over CI: Current stop() returns success but does not yet tear down the endpoint or pool.
        CI-->>API: status
        API-->>App: status
    end

    opt caller destroys handle
        App->>API: destroy_client_endpoint(handle)
        API->>Client: delete client_endpoint
        API-->>App: status
    end
```

### Implementation notes

- `ConfigManager::loadConfig` currently passes the `IDENTITY` section name to
  each of the IDMS, SIP, and MCX config loaders; logging thresholds are read
  from the `LOG` section by `ConfigBase`.
- The start sequence assumes the caller has successfully called `loadIniFile`
  first. The current lifecycle code checks that a `ConfigManager` exists, not
  that a configuration was successfully loaded.
- PJSIP initialization and the pool's PJSIP log message originate in
  `Pool::create_sip_pool`; configure the PJSIP log writer there if those
  initialization messages should use the custom writer.
- In the current `pool.cpp`, `set_pj_minimum_level` is not inside the
  `status == PJ_SUCCESS` branch because that `if` has no braces; it is called
  even if initialization failed.
- The current `ClientImpl::stop` and handle destruction paths do not yet
  perform complete cleanup of PJSIP resources and owned pointers.
