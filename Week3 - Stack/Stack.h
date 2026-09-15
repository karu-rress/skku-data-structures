#ifndef _STACK_H_
#define _STACK_H_

#include <stdbool.h>

#define MAX 100

typedef struct {
    int *items;
    int top;
    int capacity;
} Stack;

Stack *create();
void push(Stack *s, int item);
int pop(Stack *s);
int peek(Stack *s);
bool isEmpty(Stack *s);
bool isFull(Stack *s);
void destroy(Stack *s);

#endif