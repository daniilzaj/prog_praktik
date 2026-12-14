#include <locale.h>
#include <stdio.h>
#include <wchar.h>
#include "stringfunc.h"

#define N 65536

wchar_t text[N];

void run(const wchar_t *text, int n)
{
    printf("Пример %d\nЧастоты:\n", n);
    frequency(text);
    printf("Сумма цифр: ");
    sum_digits(text);
    printf("Количество слов: ");
    count_words(text);
    printf("Транслитерация:\n");
    transliterate(text);
    printf("\n");
}

int main(void)
{
    size_t len = 0;
    int number = 1, empty = 1;
    wint_t c;

    if (!setlocale(LC_ALL, "")) return 1;

    while ((c = getwchar()) != WEOF) {
        if (c == L'\n' && empty) {
            if (len) {
                text[len] = L'\0';
                run(text, number++);
                len = 0;
            }
        } else {
            if (len == N - 1) return 1;
            text[len++] = (wchar_t)c;
        }
        empty = c == L'\n';
    }
    if (ferror(stdin)) return 1;
    if (len) {
        text[len] = L'\0';
        run(text, number);
    }
    return 0;
}
