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

Queue *createQueue();
bool isEmptyQueue(Queue *q);
bool isFullQueue(Queue *q);
void enqueue(Queue *q, int value);
int dequeue(Queue *q);
int peekQueue(Queue *q);
void destroyQueue(Queue *q);
int sizeQueue(Queue *q);

#endif
