#include "Queue.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

Queue *create() {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->items = (int *)calloc(MAX, sizeof(int));
    q->front = 0;
    q->rear = 0;
    q->size = 0;
    q->capacity = MAX;
    return q;
}

bool isEmpty(Queue *q) {
    return q->size == 0
}

bool isFull(Queue *q) {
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

int peek(Queue *q) {
    if (isEmpty(q)) {
        fprintf(stderr, "Cannot peek. Queue is empty.\n");
        return INT_MIN;
    }
    return q->items[q->front];
}

void destroy(Queue *q) {
    free(q->items);
    free(q);
}

int size(Queue *q) {
    return q->size;
}