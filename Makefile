CC      ?= cc
CFLAGS  ?= -std=c11 -Wall -Wextra -Wpedantic -O2 -D_GNU_SOURCE
PREFIX  ?= /usr/local

SRCS = src/main.c src/hex.c src/detect.c src/ds4.c src/crc32.c
OBJS = $(SRCS:.c=.o)

ps4-colors: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

install: ps4-colors
	install -Dm755 ps4-colors $(DESTDIR)$(PREFIX)/bin/ps4-colors

clean:
	rm -f ps4-colors src/*.o

.PHONY: install clean
