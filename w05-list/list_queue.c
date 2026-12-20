#include "list_queue.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

Queue *create() {
    Queue *q = malloc(sizeof(*q));
    q->front = NULL;
    q->rear = NULL;

    return q;
}

bool isEmpty(Queue *q) {
    return q->front == NULL;
}

void enqueue(Queue *q, int x) {
    Node *newNode = malloc(sizeof(*newNode));
    newNode->data = x;
    newNode->next = NULL;

    if (isEmpty(q)) {
        q->front = newNode;
        q->rear = newNode; // Empty queue: first node
    }
    else {
        q->rear->next = newNode; // place after the current rear
        q->rear = newNode; // rear: new node
    }
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        fprintf(stderr, "Underflow.\n");
        return INT_MIN;
    }
    Node *temp = q->front;
    int x = temp->data;

    q->front = temp->next;
    if (q->front == NULL) {
        q->rear = NULL; // Queue is now empty
    }
    free(temp);
    return x;
}

int peek(Queue *q) {
    if (isEmpty(q)) {
        fprintf(stderr, "Cannot peek. Queue is empty.\n");
        return INT_MIN;
    }
    return q->front->data;
}

void destroy(Queue *q) {
    Node *current = q->front;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    free(q);
}
