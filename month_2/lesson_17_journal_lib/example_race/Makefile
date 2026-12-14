CC      = gcc
CFLAGS  = -Wall -Wextra -Wpedantic -std=c11


.PHONY: all clean

all: main

main: main.c logger/logger.a
	$(CC) $(CFLAGS) main.c logger/logger.a -o main -pthread

logger/logger.a: logger/logger.c logger/logger.h
	$(MAKE) -C logger

clean:
	rm -f main a.out
	$(MAKE) -C logger clean
