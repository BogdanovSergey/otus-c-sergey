#include <stdio.h>
#include <stdlib.h>
#include "logger.h"

FILE * filePtr = NULL;

int log_init(const char * filepath) {
    filePtr = fopen(filepath, "w+");


    return EXIT_SUCCESS;
}

void log_close() {
    fclose(filePtr);
}



void log_write_impl(log_level_t level, const char *file, int line, const char *func, const char *message) {

    fprintf(filePtr, "www %d", 123);

}

