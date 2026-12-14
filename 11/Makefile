CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic

.PHONY: all clean

all: main output.txt

main: main.c structfunc.c structfunc.h
	$(CC) $(CFLAGS) main.c structfunc.c -o main

output.txt: main input.txt
	./main < input.txt > output.txt

clean:
	rm -f main output.txt
