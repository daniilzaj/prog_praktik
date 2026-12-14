#ifndef STRUCTFUNC_H
#define STRUCTFUNC_H

#include <stdio.h>

#define N 10
#define S 32

typedef struct {
    char name[S];
    char surname[S];
    int age;
    int course;
} Student;

int student_set(Student *x);
void student_view(const Student x, int id);

#endif
