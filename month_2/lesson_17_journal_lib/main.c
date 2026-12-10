#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "logger/logger.h"


int main(int argc  __attribute__((unused)), char **argv  __attribute__((unused))) {
    char * logfile = "./logfile.log";
    char * mode = "a+";

    log_init(logfile, mode);

    /* Пример записи в лог */
    LOG_INFO("Starting 1st thread");
    LOG_DEBUG("debug example");
    LOG_WARNING("warn example");
    LOG_ERROR("error example");


    /* Пример ловли проблемного malloc с записью ошибки в лог */
    long int n = 9999999999999999;
    char *buf = malloc(n);
    if (buf == NULL) {
        int err = errno;
        char msg[128];
        snprintf(msg, sizeof(msg), "malloc(%lu) failed: %s", n, strerror(err));
        LOG_ERROR(msg);
        return EXIT_FAILURE;
    }

    free(buf);

    log_close();

    return EXIT_SUCCESS;
}
