#include "ListStack.h"

#include <stdio.h>
#include <stdlib.h>

Stack *create() {
    Stack *s = (Stack *)malloc(sizeof(Stack));
    s->top = NULL;

    return s;
}

bool isEmpty(Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, int x) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = x;
    newNode->next = s->top; // current node's next: old top

    s->top = newNode; // new top: current node
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        fprintf(stderr, "Underflow.\n");
        return INT_MIN;
    }
    Node *temp = s->top;
    int x = temp->data;

    s->top = temp->next;
    free(temp);
    return x;
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        fprintf(stderr, "Cannot peek. Stack is empty.\n");
        return INT_MIN;
    }
    return s->top->data;
}

void destroy(Stack *s) {
    Node *current = s->top;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    free(s);
}