#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <time.h>
#include <pthread.h>
#include "logger/logger.h"

#define NTHREADS 10

static void *worker(void *arg) {
    int id = (int)(intptr_t)arg;
    unsigned seed = (unsigned)time(NULL) ^ (unsigned)(id + 1) * 7919u;
    unsigned delay = (unsigned)rand_r(&seed) % 10;
    char msg[64];

    snprintf(msg, sizeof(msg), "thread %d start, sleep %u s", id, delay);
    LOG_INFO(msg);

    sleep(delay);

    snprintf(msg, sizeof(msg), "thread %d done (%u)", id, delay);
    LOG_INFO(msg);

    return NULL;
}

int main(void) {
    char *logfile = "./logfile.log";
    pthread_t threads[NTHREADS];

    if (log_init(logfile) != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    for (int i = 0; i < NTHREADS; i++) {
        if (pthread_create(&threads[i], NULL, worker, (void *)(intptr_t)i) != 0) {
            perror("pthread_create");
            log_close();
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < NTHREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    log_close();
    return EXIT_SUCCESS;
}
