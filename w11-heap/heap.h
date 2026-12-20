#ifndef _HEAP_H_
#define _HEAP_H_

#include <stdbool.h>

#define MAX 100

typedef struct {
    int size;
    int capacity;
    int *arr;
} Heap;

Heap *create();
void insert(Heap *heap, int value);
int deleteRoot(Heap *heap);
void traversal(Heap *heap);
void destroy(Heap *heap);

void heapifyUp(Heap *heap, int index);
void heapifyDown(Heap *heap, int index);

#endif
