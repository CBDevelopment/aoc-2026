CC     = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wconversion -g -O0 -I.

dec%/main: dec%/main.c helpers.c helpers.h
	$(CC) $(CFLAGS) $< helpers.c -o $@

clean:
	rm -f dec*/main

.PHONY: clean