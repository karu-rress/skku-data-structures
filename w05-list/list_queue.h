#ifndef _LISTQUEUE_H_
#define _LISTQUEUE_H_

#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *front;
    Node *rear;
} Queue;

Queue *create();
bool isEmpty(Queue *q);
void enqueue(Queue *q, int x);
int dequeue(Queue *q);
int peek(Queue *q);
void destroy(Queue *q);

#endif // _LISTQUEUE_H_