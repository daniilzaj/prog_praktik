#include <stdio.h>

static int ok(int c)
{
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') || c >= 128;
}

int main(void)
{
    int x, in = 0, w = 0, i;
    int a[] = {4, 5, 8, 1, 6, 9, 3, 10, 2, 7};
    int b[] = {7, 9, 10, 4, 1, 8, 2, 5, 6, 3};
    int c[] = {1, 4, 6, 7, 10, 3, 9, 8, 2, 5};

    while ((x = getchar()) != EOF && x != '\n' && x != '\r') {
        if (ok(x)) {
            if (!in) {
                ++w;
                in = 1;
            }
        } else {
            in = 0;
        }
    }
    i = (9 + w) % 10;
    printf("words: %d\nindex: %d\n2/%d\n3/%d\n4/%d\n", w, i, a[i], b[i], c[i]);
    return 0;
}
