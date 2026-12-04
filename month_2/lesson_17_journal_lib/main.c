#include <stdio.h>
#include <stdlib.h>
#include "logger.h"


int main() {

    char * logfile = "./logfile.log";

    log_init(logfile);

    log_close();

    return EXIT_SUCCESS;
}