#ifndef _LISTSTACK_H_
#define _LISTSTACK_H_

#include <stdbool.h>

typedef struct Node {
    int data;
    Node *next;
} Node;

typedef struct Stack {
    Node *top;
} Stack;

Stack *create();
bool isEmpty(Stack *s);
void push(Stack *s, int x);
int pop(Stack *s);
int peek(Stack *s);
void destroy(Stack *s);

#endif // _LISTSTACK_H_
