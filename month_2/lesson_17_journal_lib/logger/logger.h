#ifndef LOGGER
#define LOGGER

typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    _LOG_LEVEL_COUNT
} log_level_t;


int log_init(const char * filepath, const char * mode);
void log_close(void);


/* Внутренняя функция (не вызывать напрямую!) */
void log_write_impl(log_level_t level, const char *file, int line, const char *func, const char *message);

/* Публичные макросы */
#define LOG_DEBUG(msg)   log_write_impl(LOG_LEVEL_DEBUG,   __FILE__, __LINE__, __func__, msg)
#define LOG_INFO(msg)    log_write_impl(LOG_LEVEL_INFO,    __FILE__, __LINE__, __func__, msg)
#define LOG_WARNING(msg) log_write_impl(LOG_LEVEL_WARNING, __FILE__, __LINE__, __func__, msg)
#define LOG_ERROR(msg)   log_write_impl(LOG_LEVEL_ERROR,   __FILE__, __LINE__, __func__, msg)


void get_timestamp(char *buf, size_t buf_size);

#endif
