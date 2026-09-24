#ifndef _QUEUE_H_
#define _QUEUE_H_

#include <stdbool.h>

#define MAX 100

typedef struct {
    int *items;
    int front;
    int rear;
    int size; // to distinguish empty or full
    int capacity;
} Queue;

Queue *create();
bool isEmpty(Queue *q);
bool isFull(Queue *q);
void enqueue(Queue *q, int value);
int dequeue(Queue *q);
int peek(Queue *q);
void destory(Queue *q);
int size(Queue *q);

#endif