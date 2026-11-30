/* ENCODING: UTF-8 */
#include <stdio.h>

#include "stringfunc.h"

#define TEXT_CAP 65536U

static int same(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0' && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

static int read_text(char *text, size_t cap, size_t *len)
{
    int ch;

    *len = 0;
    while ((ch = fgetc(stdin)) != EOF) {
        if (*len + 1 >= cap) {
            return 0;
        }
        text[*len] = (char)ch;
        ++*len;
    }
    text[*len] = '\0';
    return ferror(stdin) == 0;
}

static void usage(const char *name)
{
    fprintf(stderr, "Использование: %s 1|2/6|3/1|4/10 < input.txt > output.txt\n", name);
}

int main(int argc, char **argv)
{
    static char text[TEXT_CAP];
    size_t len;
    size_t words;
    int index;

    if (argc != 2) {
        usage(argv[0]);
        return 2;
    }
    if (!read_text(text, TEXT_CAP, &len)) {
        fprintf(stderr, "Ошибка чтения: текст слишком длинный или поток повреждён.\n");
        return 1;
    }

    if (same(argv[1], "1")) {
        sf_print_frequency(text, len, stdout);
        return ferror(stdout) != 0;
    }

    words = sf_count_first_line_words(text, len);
    index = (9 + (int)(words % 10U)) % 10;
    if (index != 4) {
        fprintf(stderr, "Этот текст даёт индекс %d, а проект рассчитан на индекс 4.\n", index);
        return 4;
    }

    if (same(argv[1], "2/6")) {
        printf("%llu\n", sf_sum_digits(text, len));
    } else if (same(argv[1], "3/1")) {
        printf("%zu\n", sf_count_words_by_first_last(text, len));
    } else if (same(argv[1], "4/10")) {
        sf_transliterate_russian(text, len, stdout);
    } else {
        fprintf(stderr, "Маршрут не входит в вариант с индексом 4.\n");
        return 4;
    }
    return ferror(stdout) != 0;
}
