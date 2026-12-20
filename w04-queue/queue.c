#include "queue.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

Queue *createQueue() {
    Queue *q = malloc(sizeof(*q));
    q->items = calloc(MAX, sizeof(*q->items));
    q->front = 0;
    q->rear = 0;
    q->size = 0;
    q->capacity = MAX;

    return q;
}

bool isEmptyQueue(Queue *q) {
    return q->size == 0;
}

bool isFullQueue(Queue *q) {
    return q->size == q->capacity;
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        fprintf(stderr, "Cannot enqueue. Queue is full.\n");
        return;
    }
    q->items[q->rear] = value;
    q->rear = (q->rear + 1) % q->capacity;
    q->size++;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        fprintf(stderr, "Cannot dequeue. Queue is empty.\n");
        return INT_MIN;
    }
    int item = q->items[q->front];
    q->size--;
    q->front = (q->front + 1) % q->capacity;
    return item;
}

int peekQueue(Queue *q) {
    if (isEmpty(q)) {
        fprintf(stderr, "Cannot peek. Queue is empty.\n");
        return INT_MIN;
    }
    return q->items[q->front];
}

void destroyQueue(Queue *q) {
    free(q->items);
    free(q);
}

int sizeQueue(Queue *q) {
    return q->size;
}
