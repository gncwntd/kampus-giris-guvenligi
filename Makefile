CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2

kampus_giris: $(wildcard src/*.c) $(wildcard src/*.h)
	$(CC) $(CFLAGS) $(wildcard src/*.c) -o $@
