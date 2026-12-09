#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "logger.h"

FILE * filePtr = NULL;
char timeBuf[64];
const char * TMSG[_LOG_LEVEL_COUNT] = {
    [LOG_LEVEL_DEBUG] = "DEBUG",    /* 0 - too many words (debug+info+warn+errors) */
    [LOG_LEVEL_INFO] = "INFO",      /* 1 - only info+warn+errors */
    [LOG_LEVEL_WARNING] = "WARN",   /* 2 - only warn+errors */
    [LOG_LEVEL_ERROR] = "ERROR"     /* 4 - normal work, only errors */
};
char * default_log_file = "./logfile.log";
char * default_mode = "a+";


int log_init(const char * filepath, const char * mode) {
    get_timestamp(timeBuf, sizeof(timeBuf));

    if(filePtr == NULL) {
        filePtr = fopen(filepath, mode);
    }
    if(filePtr != NULL) {
        printf("[%s] [%s] log_init success: %s\n", timeBuf, TMSG[LOG_LEVEL_INFO], filepath);
        return EXIT_SUCCESS;
    } else {
        printf("[%s] [%s] log_init failure: %s\n", timeBuf, TMSG[LOG_LEVEL_ERROR], filepath);
        return EXIT_FAILURE;
    }

    
}

void log_close() {
    get_timestamp(timeBuf, sizeof(timeBuf));
    if(filePtr == NULL)  {
        printf("Nothing to close\n");
        return;
    }


    if(fclose(filePtr) == 0) {
        printf("[%s] [%s] log_close success\n", timeBuf, TMSG[LOG_LEVEL_INFO] );
    } else {
        printf("[%s] [%s] log_close failure\n", timeBuf, TMSG[LOG_LEVEL_ERROR] );
    }
    filePtr = NULL;
}



void log_write_impl(log_level_t level, const char *file, int line, const char *func, const char *message) {
    if(filePtr == NULL)  {
        if(log_init(default_log_file, default_mode) > 0) {
            printf("log_init error\n");
            return;
        } else {
            printf("Init default log file\n");
        }
    }
    get_timestamp(timeBuf, sizeof(timeBuf));
    fprintf(filePtr, "[%s] [%s] [%s:%s():%d] %s\n", timeBuf, TMSG[level], file, func, line, message);

}

void get_timestamp(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) return;
    buf[0] = '\0';

    struct timespec ts;
    if (clock_gettime(CLOCK_REALTIME, &ts) != 0) {
        return;
    }
    struct tm tm_info;
    if (localtime_r(&ts.tv_sec, &tm_info) == NULL) {
        return;
    }
    size_t len = strftime(buf, buf_size, "%Y-%m-%d %H:%M:%S", &tm_info);
    if (len == 0) {
        return;
    }
    if (len + 4 < buf_size) {
        snprintf(buf + len, buf_size - len, ".%03ld", ts.tv_nsec / 1000000);
    }
}
