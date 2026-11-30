CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic
OUT = output_1_frequency.txt output_2_6_sum_digits.txt output_3_1_words.txt output_4_10_translit.txt output_variant.txt

.PHONY: all clean

all: main variant10 $(OUT)

main: main.c stringfunc.c stringfunc.h
	$(CC) $(CFLAGS) main.c stringfunc.c -o main

variant10: ../variant10.c
	$(CC) $(CFLAGS) ../variant10.c -o variant10

output_1_frequency.txt: main input.txt
	./main 1 < input.txt > $@

output_2_6_sum_digits.txt: main input.txt
	./main 2/6 < input.txt > $@

output_3_1_words.txt: main input.txt
	./main 3/1 < input.txt > $@

output_4_10_translit.txt: main input.txt
	./main 4/10 < input.txt > $@

output_variant.txt: variant10 input.txt
	./variant10 < input.txt > $@

clean:
	rm -f main variant10 $(OUT)
