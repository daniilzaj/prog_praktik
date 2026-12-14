#include <stdio.h>

#include "structfunc.h"

int main(void)
{
    Student group_gg_111[N];

    for (int i = 0; i < N; ++i) {
        if (!student_set(&group_gg_111[i])) {
            return 1;
        }
    }
    for (int i = 0; i < N; ++i) {
        student_view(group_gg_111[i], i);
    }
    return 0;
}
