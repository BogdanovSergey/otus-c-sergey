CC      = gcc
CFLAGS  = -Wall -Wextra -Wpedantic -std=c11
AR      = ar
ARFLAGS = crs

.PHONY: all clean logger.o logger.a


all: logger.a
	@echo "Lib build finished!"

logger.a: logger.o
	@echo "Archiving"
	$(AR) $(ARFLAGS) logger.a logger.o

logger.o: logger.c logger.h
	@echo "Compiling with -c - without linking"
	$(CC) $(CFLAGS) -c logger.c -o logger.o

clean:
	rm -f ./*.o ./*.a
