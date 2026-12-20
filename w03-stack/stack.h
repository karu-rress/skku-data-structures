#ifndef _STACK_H_
#define _STACK_H_

#include <stdbool.h>

#define MAX 100

typedef struct {
    int *items;
    int top;
    int capacity;
} Stack;

Stack *createStack();
void push(Stack *s, int item);
int pop(Stack *s);
int peek(Stack *s);
bool isEmptyStack(Stack *s);
bool isFullStack(Stack *s);
void destroyStack(Stack *s);

#endif
