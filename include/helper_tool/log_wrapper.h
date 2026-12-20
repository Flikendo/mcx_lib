#ifndef __LOG_WRAPPER_H__
#define __LOG_WRAPPER_H__

#include <pj/log.h>

/**
 * @file log_wrapper.h
 * @brief Logging Utility.
 * This is a wrapper for PJSIB log. The PJSIP logging facility is a configurable, flexible, and convenient
 * way to write logging or trace information.
 *
 * To write to the log, one uses construct like below:
 *
 * <pre>
 *   ...
 *   PRT_LOG(3, ("main.c", "Starting hello..."));
 *   ...
 *   PRT_LOG(3, ("main.c", "Hello world from process %d", pj_getpid()));
 *   ...
 * </pre>
 *
 * In the above example, the number @b 3 controls the verbosity level of
 * the information (which means "information", by convention). The string
 * "main.c" specifies the source or sender of the message.
 */

 /**
 * Declare maximum logging level/verbosity. Lower number indicates higher
 * importance, with the highest importance has level zero. The least
 * important level is five in this implementation, but this can be extended
 * by supplying the appropriate implementation.
 *
 * The level conventions:
 *  - 0: fatal error
 *  - 1: error
 *  - 2: warning
 *  - 3: info
 *  - 4: debug
 *  - 5: trace
 *  - 6: more detailed trace
 *
 * Default: 4
 */
#ifndef LOG_WRAPPER_MAX_LEVEL
#  define LOG_WRAPPER_MAX_LEVEL   5
#endif

/**
 * Write log message.
 * This is the main macro used to write text to the logging backend. 
 * @param iniLogLevel     The logging verbosity level. Lower number indicates higher
 *                        importance, with level zero indicates fatal error. Only
 *                        numeral argument is permitted (e.g. not variable).
 * @param arg             Enclosed 'printf' like arguments, with the first 
 *                        argument is the sender, the second argument is format 
 *                        string and the following arguments are variable number of 
 *                        arguments suitable for the format string.
 *
 * Sample:
 * \verbatim
   PRT_LOG(2, ("main.c", "current value is %d", value));
   \endverbatim
 * @hideinitializer
 */
#define PRT_LOG(iniLogLevel, arg) do {                               \
                                    logLevel = SWT_CASE(iniLogLevel) \
                                    PJ_LOG(logLevel,arg);            \
                                  } while (0)

/**
 * Maps log level (TRACE, DEBUG, INFO, WARNING, ERROR, CRITICAL) to PJSIP log level convention:
 *  - 0: fatal error
 *  - 1: error
 *  - 2: warning
 *  - 3: info
 *  - 4: debug
 *  - 5: trace
 *  - 6: more detailed trace
 * 
 * @param iniLogLevel incoming log level that is going to be mapped
 */
#define LOG_LEVEL_TO_PJSIP_INT(iniLogLevel) do {              \
                                            switch (iniLevel) \
                                            {                 \
                                            case TRACE:       \
                                              return 5;       \
                                            case DEBUG:       \
                                              return 4;       \
                                            case INFO:        \
                                              return 3;       \
                                            case WARNING:     \
                                              return 2;       \
                                            case ERROR:       \
                                              return 1;       \
                                            case CRITICAL:    \
                                              return 0;       \
                                            default:          \
                                              return 4;       \
                                            }                 \
                                          } while (0)

/**
 * Enum to represent log levels
 */
typedef enum LogLevel {
    TRACE,
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    CRITICAL
} LogLevel;
                              
#ifdef __cplusplus
extern "C" {
#endif

  /**
   * Configures PJSIP logging to write log messages to the console.
   * This function sets up the PJSIP logging system to write log messages to the console. 
   * It initializes the logging system and sets the log writer function to output log messages to the console.
   */
  void configure_pj_logging();

#ifdef __cplusplus
}
#endif

#endif  /* __LOG_WRAPPER_H__ */