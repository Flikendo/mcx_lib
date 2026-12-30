#include "helper_tool/log_pj_wrapper.h"

#include <time.h>
#include <pjlib.h>


/**
 * Parses PJSIP integer to log level (TRACE, DEBUG, INFO, WARNING, ERROR, CRITICAL):
 * This is PJSIP levels
 * - 0: fatal error
 * - 1: error
 * - 2: warning
 * - 3: info
 * - 4: debug
 * - 5: trace
 * - 6: more detailed trace
 * 
 * @param level incoming log level that is going to be parsed
 */
static int pjsip_int_to_log_level_int(int level) {
  switch(level) {
    case 0:
      return 5; // CRITICAL LogLevel value
    case 1:
      return 4; // ERROR LogLevel value
    case 2:
      return 3; // WARNING LogLevel value
    case 3: 
      return 2; // INFO LogLevel value
    case 4:
      return 1; // DEBUG LogLevel value
    case 5:
      return 0; // TRACE LogLevel value
    case 6:
      return 0; // TRACE LogLevel value
    default:
      return 1; // DEBUG LogLevel value
  }
}

/**
 * Parses LogLevel to PJSIP integer log level (TRACE, DEBUG, INFO, WARNING, ERROR, CRITICAL):
 * This is PJSIP levels
 * - 0: fatal error
 * - 1: error
 * - 2: warning
 * - 3: info
 * - 4: debug
 * - 5: trace
 * - 6: more detailed trace
 */
static int to_pj_max_level(LogLevel minimum)
{
    switch (minimum) {
    case CRITICAL: return 0;
    case ERROR:    return 1;
    case WARNING:  return 2;
    case INFO:     return 3;
    case DEBUG:    return 4;
    case TRACE:    return 6;
    default:       return 4;
    }
}


/**
 * Writes log messages to the console
 * @param level log level
 * @param data log message data
 * @param len length of log message
 */
static void log_writer(int level, const char *data, int len) {
  static const char* levels[] = {"TRACE", "DEBUG", "INFO", "WARNING", "ERROR", "CRITICAL", "TRACE"};
  int logLevelInt = pjsip_int_to_log_level_int(level);

  if (level < 0 || level >= 7 || len <= 0)
      return;

  pj_time_val now;
  pj_gettimeofday(&now);
    
  time_t seconds = (time_t) now.sec;
  struct tm local_time;
  if (localtime_r(&seconds, &local_time) == NULL)
    return;

  char date[24];
  size_t length = strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", &local_time);
  
  if (length == 0)
      return;

  snprintf(date + length, sizeof(date) - length, ".%03ld", now.msec);

  fprintf(stdout, "%s [%s] %.*s", date, levels[logLevelInt], len, data);
}

void configure_pj_logging() {
  pj_log_set_decor(PJ_LOG_HAS_SENDER | PJ_LOG_HAS_NEWLINE);
  pj_log_set_log_func(&log_writer);
}

void set_pj_minimum_level(LogLevel minimum) {
    pj_log_set_level(to_pj_max_level(minimum));
} 