#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "logger/logger.h"


int main() {

    char * logfile = "./logfile.log";

    log_init(logfile);
    //sleep(1);

    LOG_DEBUG("as12df");
    LOG_INFO("ыва");
    LOG_WARNING("фыва");
    LOG_ERROR("asdf");

    log_close();

    return EXIT_SUCCESS;
}