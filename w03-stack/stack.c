#include "stack.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

Stack *createStack() {
    Stack *s = malloc(sizeof(*s));
    s->items = calloc(MAX, sizeof(*s->items));
    s->top = -1; // NOTE: -1 here for empty
    s->capacity = MAX;

    return s;
}

void push(Stack *s, int item) {
    if (isFull(s)) { // error
        fprintf(stderr, "Cannot push. Stack is full.\n");
        return;
    }
    s->top++; // Increase top before push
    s->items[s->top] = item;
}

int pop(Stack *s) {
    if (isEmpty(s)) { // error
        fprintf(stderr, "Cannot pop. Stack is empty.\n");
        return INT_MIN;
    }
    int data = s->items[s->top];
    s->top--; // Decrease top after pop
    return data;
}

int peek(Stack *s) {
    if (isEmpty(s)) { // error
        fprintf(stderr, "Cannot peek. Stack is empty.\n");
        return INT_MIN;
    }
    return s->items[s->top];
}

bool isEmptyStack(Stack *s) {
    return (s->top == -1);
}

bool isFullStack(Stack *s) {
    return (s->top == s->capacity - 1);
}

void destroyStack(Stack *s) {
    free(s->items);
    s->items = NULL;

    free(s);
    s = NULL;
}
