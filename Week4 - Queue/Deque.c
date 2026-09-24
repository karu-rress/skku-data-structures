#include "Deque.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Deque *create() {
    Deque *dq = (Deque *)malloc(sizeof(Deque));
    dq->items = (int *)calloc(MAX, sizeof(int));
    dq->front = 0;
    dq->rear = 0;
    dq->size = 0;
    dq->capacity = MAX;
    return dq;
}

void addFront(Deque *dq, int value) {
    if (isFull(dq)) {
        fprintf(stderr, "Cannot add front. Deque is full.\n");
        return;
    }
    dq->front--;
    dq->front += (dq->front < 0) ? dq->capacity : 0;
    dq->size++;
    dq->items[dq->front] = value;
}

int deleteFront(Deque *dq) {
    if (isEmpty(dq)) {
        fprintf(stderr, "Cannot delete front. Deque is empty.\n");
        return INT_MIN;
    }
    int item = dq->items[dq->front];
    dq->size--;
    dq->front = (dq->front + 1) % dq->capacity;
    return item;
}

int getFront(Deque *dq) {
    if (isEmpty(dq)) {
        fprintf(stderr, "Cannot get front. Deque is empty.\n");
        return INT_MIN;
    }
    return dq->items[dq->front];
}

void addRear(Deque *dq, int value) {
    if (isFull(dq)) {
        fprintf(stderr, "Cannot add rear. Deque is full.\n");
        return;
    }
    dq->items[dq->rear] = value;
    dq->rear = (dq->rear + 1) % dq->capacity;
    dq->size++;
}

int deleteRear(Deque *dq) {
    if (isEmpty(dq)) {
        fprintf(stderr, "Cannot delete rear. Deque is empty.\n");
        return INT_MIN;
    }
    dq->rear += -1 + (dq->rear - 1 < 0 ? dq->capacity : 0);
    dq->size--;
    return dq->items[dq->rear];
}

int getRear(Deque *dq) {
    if (isEmpty(dq)) {
        fprintf(stderr, "Cannot get rear. Deque is empty.\n");
        return INT_MIN;
    }
    return dq->items[dq->rear - 1 + (dq->rear - 1 < 0 ? dq->capacity : 0)];
}

bool isEmpty(Deque *dq) {
    return dq->size == 0;
}

bool isFull(Deque *dq) {
    return dq->size == dq->capacity;
}

int size(Deque *dq) {
    return dq->size;
}

void destory(Deque *dq) {
    free(dq->items);
    free(dq);
}

bool isPalindrome(char *str) {
    int len = strlen(str);
    Deque *dq = create();
    for (int i = 0; i < len; i++)
        addRear(dq, str[i]);

    while (size(dq) > 1) {
        char frontChar = deleteFront(dq);
        char rearChar = deleteRear(dq);
        if (frontChar != rearChar)
            return false;
    }
    return true;
}