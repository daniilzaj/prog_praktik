#include "stringfunc.h"

static size_t next_utf8(const char *text, size_t len, size_t pos, unsigned *code)
{
    unsigned char a;
    unsigned char b;

    a = (unsigned char)text[pos];
    if (a < 0x80U) {
        *code = a;
        return 1;
    }
    if (a >= 0xC2U && a <= 0xDFU && pos + 1 < len) {
        b = (unsigned char)text[pos + 1];
        if ((b & 0xC0U) == 0x80U) {
            *code = ((unsigned)(a & 0x1FU) << 6) | (unsigned)(b & 0x3FU);
            return 2;
        }
    }
    *code = a;
    return 1;
}

static int is_letter(unsigned code)
{
    return (code >= 'A' && code <= 'Z') || (code >= 'a' && code <= 'z') ||
           (code >= 0x0410U && code <= 0x044FU) || code == 0x0401U ||
           code == 0x0451U;
}

static int is_digit_code(unsigned code)
{
    return code >= '0' && code <= '9';
}

static int is_word_code(unsigned code)
{
    return is_letter(code) || is_digit_code(code);
}

static void put_code(unsigned code, FILE *out)
{
    if (code < 0x80U) {
        fputc((int)code, out);
    } else {
        fputc((int)(0xC0U | (code >> 6)), out);
        fputc((int)(0x80U | (code & 0x3FU)), out);
    }
}

static void put_ascii(const char *text, FILE *out)
{
    while (*text != '\0') {
        fputc((unsigned char)*text, out);
        ++text;
    }
}

size_t sf_count_first_line_words(const char *text, size_t len)
{
    size_t pos = 0;
    size_t count = 0;
    int in_word = 0;
    unsigned code;

    while (pos < len) {
        pos += next_utf8(text, len, pos, &code);
        if (code == '\n' || code == '\r') {
            break;
        }
        if (is_word_code(code)) {
            if (!in_word) {
                ++count;
                in_word = 1;
            }
        } else {
            in_word = 0;
        }
    }
    return count;
}

/* Задача 1 */
void sf_print_frequency(const char *text, size_t len, FILE *out)
{
    static unsigned codes[65536];
    static size_t counts[65536];
    size_t used = 0;
    size_t pos = 0;
    size_t i;
    size_t j;
    unsigned code;

    while (pos < len) {
        pos += next_utf8(text, len, pos, &code);
        i = 0;
        while (i < used && codes[i] < code) {
            ++i;
        }
        if (i < used && codes[i] == code) {
            ++counts[i];
        } else {
            for (j = used; j > i; --j) {
                codes[j] = codes[j - 1];
                counts[j] = counts[j - 1];
            }
            codes[i] = code;
            counts[i] = 1;
            ++used;
        }
    }
    for (i = 0; i < used; ++i) {
        if (codes[i] == '\n') {
            fputs("\\n", out);
        } else if (codes[i] == '\t') {
            fputs("\\t", out);
        } else if (codes[i] == '\r') {
            fputs("\\r", out);
        } else {
            put_code(codes[i], out);
        }
        fprintf(out, "\t%zu\n", counts[i]);
    }
}

/* Задача 2/6 */
unsigned long long sf_sum_digits(const char *text, size_t len)
{
    size_t pos = 0;
    unsigned code;
    unsigned long long sum = 0;

    while (pos < len) {
        pos += next_utf8(text, len, pos, &code);
        if (is_digit_code(code)) {
            sum += (unsigned long long)(code - '0');
        }
    }
    return sum;
}

/* Задача 3/1 */
size_t sf_count_words_by_first_last(const char *text, size_t len)
{
    size_t pos = 0;
    size_t count = 0;
    unsigned target = 0;
    unsigned first;
    unsigned code;
    int in_word = 0;
    int first_word_done = 0;
    int first_word_has_letter = 0;

    while (pos < len && !first_word_done) {
        pos += next_utf8(text, len, pos, &code);
        if (!in_word && is_word_code(code)) {
            in_word = 1;
        }
        if (in_word && is_letter(code)) {
            target = code;
            first_word_has_letter = 1;
        }
        if (in_word && !is_word_code(code)) {
            first_word_done = 1;
        }
    }
    if (!first_word_done && in_word) {
        first_word_done = 1;
    }
    if (!first_word_done || !first_word_has_letter) {
        return 0;
    }

    pos = 0;
    in_word = 0;
    while (pos < len) {
        pos += next_utf8(text, len, pos, &code);
        if (!in_word && is_word_code(code)) {
            in_word = 1;
            first = code;
            if (first == target) {
                ++count;
            }
        } else if (in_word && !is_word_code(code)) {
            in_word = 0;
        }
    }
    return count;
}

/* Задача 4/10 */
void sf_transliterate_russian(const char *text, size_t len, FILE *out)
{
    static const char *low[] = {
        "a", "b", "v", "g", "d", "e", "zh", "z", "i", "y", "k",
        "l", "m", "n", "o", "p", "r", "s", "t", "u", "f", "kh",
        "ts", "ch", "sh", "shch", "", "y", "", "e", "yu", "ya"
    };
    static const char *up[] = {
        "A", "B", "V", "G", "D", "E", "Zh", "Z", "I", "Y", "K",
        "L", "M", "N", "O", "P", "R", "S", "T", "U", "F", "Kh",
        "Ts", "Ch", "Sh", "Shch", "", "Y", "", "E", "Yu", "Ya"
    };
    size_t pos = 0;
    unsigned code;

    while (pos < len) {
        pos += next_utf8(text, len, pos, &code);
        if (code == 0x0451U) {
            put_ascii("yo", out);
        } else if (code == 0x0401U) {
            put_ascii("Yo", out);
        } else if (code >= 0x0430U && code <= 0x044FU) {
            put_ascii(low[code - 0x0430U], out);
        } else if (code >= 0x0410U && code <= 0x042FU) {
            put_ascii(up[code - 0x0410U], out);
        } else {
            put_code(code, out);
        }
    }
}
