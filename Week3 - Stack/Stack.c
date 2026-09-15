#include "Stack.h"
#include <stdio.h>
#include <stdlib.h>

Stack *create() {
    Stack *s = (Stack *)malloc(sizeof(Stack));
    s->items = (int *)calloc(MAX, sizeof(int));
    s->top = -1; // NOTE: -1 here for empty
    s->capacity = MAX;
    return s;
}

void push(Stack *s, int item) {
    if (isFull(s)) {
        perror("Cannot push. Stack is full.");
        // error
    }
    else {
        s->top++; // Increase top before push
        s->items[s->top] = item;
    }
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        perror("Cannot pop. Stack is empty.");
        return INT_MIN; // error
    }
    else {
        int data = s->items[s->top];
        s->top--; // Decrease top after pop
        return data;
    }
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        perror("Cannot peek. Stack is empty.");
        return INT_MIN; // error
    }
    else {
        return s->items[s->top];
    }
}

bool isEmpty(Stack *s) {
    if (s->top == -1)
        return true;
    else
        return false;
}

bool isFull(Stack *s) {
    if (s->top == s->capacity - 1)
        return true;
    else
        return false;
}

void destroy(Stack *s) {
    free(s->items);
    s->items = NULL;
    free(s);
    s = NULL;
}