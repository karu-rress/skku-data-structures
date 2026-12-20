#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int midterm;
    int final;
    int attendance;
    int assignment;
} Student;

int main() {
    Student student_array[90];
    printf("Size of int type: %zu bytes\n", sizeof(int));
    printf("Size of Student struct: %zu bytes\n", sizeof(Student));
    printf("Size of student_array: %zu bytes\n", sizeof(student_array));
    printf("Value of student_array: %p\n", (void*)student_array);
    printf("Address of student_array[0]: %p\n", (void*)&student_array[0]);
    printf("Address of student_array[0].id: %p\n", (void*)&student_array[0].id);

    Student *student_ptr = malloc(sizeof(*student_ptr) * 90);
    printf("Initial midterm score of the first student: %d\n", student_ptr[0].midterm);
    free(student_ptr);

    return 0;
}
