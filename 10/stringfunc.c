#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>
#include "stringfunc.h"

#define CODES 1114112

int counts[CODES];

int is_word(wchar_t c)
{
    return iswalpha(c) || iswdigit(c);
}

void frequency(const wchar_t *s)
{
    for (int i = 0; i < CODES; ++i){
        counts[i] = 0;}
    for (int i = 0; s[i]; ++i)
        if ((unsigned)s[i] < CODES) ++counts[(unsigned)s[i]];

    for (int i = 0; i < CODES; ++i) {
        if (!counts[i]) continue;
        if (i == L'\n') printf("\\n");
        else if (i == L'\t') printf("\\t");
        else if (i == L'\r') printf("\\r");
        else printf("%lc", (wint_t)i);
        printf("\t%d\n", counts[i]);
    }
}

void sum_digits(const wchar_t *s)
{
    int sum = 0;
    for (int i = 0; s[i]; ++i)
        if (s[i] >= L'0' && s[i] <= L'9') sum += s[i] - L'0';
    printf("%d\n", sum);
}

void count_words(const wchar_t *s)
{
    int i = 0, count = 0, in_word = 0;
    wchar_t last = 0;

    while (s[i] && !is_word(s[i])) ++i;
    while (s[i] && is_word(s[i])) {
        if (iswalpha(s[i])) last = s[i];
        ++i;
    }
    if (last) {
        for (i = 0; s[i]; ++i) {
            if (is_word(s[i])) {
                if (!in_word && s[i] == last) ++count;
                in_word = 1;
            } else in_word = 0;
        }
    }
    printf("%d\n", count);
}

void transliterate(const wchar_t *s)
{
    const wchar_t *abc = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    const char *trans[] = {"a", "b", "v", "g", "d", "e", "yo", "zh", "z", "i", "y", "k", "l", "m", "n", "o", "p", "r", "s", "t", "u", "f", "kh", "ts", "ch", "sh", "shch", "", "y", "", "e", "yu", "ya"};

    for (int i = 0; s[i]; ++i) {
        const wchar_t *p = wcschr(abc, towlower(s[i]));
        if (p) {
            const char *t = trans[p - abc];
            if (*t && iswupper(s[i])) {
                putchar(*t - 'a' + 'A');
                ++t;
            }
            printf("%s", t);
        } else printf("%lc", (wint_t)s[i]);
    }
}
