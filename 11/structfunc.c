#include "structfunc.h"

int student_set(Student *x)
{
    if (scanf("%31s %31s %d %d", x->name, x->surname, &x->age, &x->course) != 4) {
        return 0;
    }
    return x->age >= 14 && x->age <= 100 && x->course >= 1 && x->course <= 6;
}

void student_view(const Student x, int id)
{
    printf("Студент %d\n", id + 1);
    printf("Имя: %s\n", x.name);
    printf("Фамилия: %s\n", x.surname);
    printf("Возраст: %d\n", x.age);
    printf("Курс: %d\n", x.course);
    putchar('\n');
}
