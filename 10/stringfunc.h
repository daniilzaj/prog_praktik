#ifndef STRINGFUNC_H
#define STRINGFUNC_H

#include <stddef.h>
#include <stdio.h>

size_t sf_count_first_line_words(const char *text, size_t len);
void sf_print_frequency(const char *text, size_t len, FILE *out);
unsigned long long sf_sum_digits(const char *text, size_t len);
size_t sf_count_words_by_first_last(const char *text, size_t len);
void sf_transliterate_russian(const char *text, size_t len, FILE *out);

#endif
