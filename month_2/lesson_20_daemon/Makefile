CFLAGS  = -Wall -Wextra -Wpedantic -std=c11
LDLIBS  = -lconfuse
CC = gcc

all: fdaemon.c client.c
	$(CC) $(CFLAGS) fdaemon.c -o fdaemon $(LDLIBS)
	$(CC) $(CFLAGS) client.c -o client $(LDLIBS)
