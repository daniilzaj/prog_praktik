CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic
.PHONY: all clean

all: main
	./main < input.txt > output.txt

main: main.c stringfunc.c stringfunc.h
	$(CC) $(CFLAGS) main.c stringfunc.c -o main

clean:
	rm -f main
