CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
SRC_COMMON = src/ht.c

all: day01

day%: src/day%.c $(SRC_COMMON) src/ht.h
	$(CC) $(CFLAGS) -o $@ $(filter %.c,$^)

clean:
	rm -f day01

.PHONY: all clean
