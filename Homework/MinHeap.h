#ifndef MINHEAP_H
#define MINHEAP_H

#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE + 1]; // data[0] is unused
    int size;
} MinHeap;

MinHeap *create(void);
void destroy(MinHeap *heap);
int isEmpty(const MinHeap *heap);
void heapifyUp(MinHeap *heap, int index);
void heapifyDown(MinHeap *heap, int index);
int insert(MinHeap *heap, int key);
int getMin(const MinHeap *heap);
int deleteMin(MinHeap *heap);
long long mergeCost(const int weights[], int n);

static void swapValues(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void destroy(MinHeap *heap) {
    free(heap);
}

int isEmpty(const MinHeap *heap) {
    return heap == NULL || heap->size == 0;
}

MinHeap *create(void) {
    MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
    if (heap == NULL) {
        return NULL;
    }
    heap->size = 0;
    return heap;
}

void heapifyUp(MinHeap *heap, int index) {
    if (heap == NULL || index <= 1 || index > heap->size)
        return;

    int parent = index / 2;
    if (heap->data[parent] > heap->data[index]) {
        swapValues(&heap->data[parent], &heap->data[index]);
        heapifyUp(heap, parent);
    }
}

void heapifyDown(MinHeap *heap, int index) {
    if (heap == NULL || index < 1 || index > heap->size)
        return;

    int left = 2 * index;
    int right = 2 * index + 1;
    int smallest = index;

    if (left <= heap->size && heap->data[left] < heap->data[smallest]) {
        smallest = left;
    }
    if (right <= heap->size && heap->data[right] < heap->data[smallest]) {
        smallest = right;
    }
    if (smallest != index) {
        swapValues(&heap->data[index], &heap->data[smallest]);
        heapifyDown(heap, smallest);
    }
}

int insert(MinHeap *heap, int key) {
    if (heap == NULL || heap->size >= MAX_SIZE) {
        return 0;
    }

    heap->size++;
    heap->data[heap->size] = key;
    heapifyUp(heap, heap->size);
    return 1;
}

int getMin(const MinHeap *heap) {
    if (isEmpty(heap)) {
        return -1;
    }
    return heap->data[1];
}

int deleteMin(MinHeap *heap) {
    if (isEmpty(heap)) {
        return -1;
    }

    int min_val = heap->data[1];
    heap->data[1] = heap->data[heap->size];
    heap->size--;
    heapifyDown(heap, 1);
    return min_val;
}

long long mergeCost(const int weights[], int n) {
    if (n <= 1 || weights == NULL) {
        return 0;
    }

    MinHeap *heap = create();
    if (heap == NULL)
        return 0;

    for (int i = 0; i < n; i++) {
        insert(heap, weights[i]);
    }

    long long result = 0;
    while (heap->size > 1) {
        int a = deleteMin(heap);
        int b = deleteMin(heap);

        result += a + b;
        insert(heap, a + b);
    }

    destroy(heap);
    return result;
}

#endif // MINHEAP_H
