#include "heap.h"

#include <stdio.h>
#include <stdlib.h>

Heap *create() {
    Heap *heap = malloc(sizeof(*heap));
    heap->size = 0;
    heap->capacity = MAX;
    heap->arr = calloc(heap->capacity, sizeof(*heap->arr));
    return heap;
}

void insert(Heap *heap, int value) {
    if (heap->size >= heap->capacity) {
        fprintf(stderr, "Error: Heap is full!\n");
        return;
    }

    heap->size++;
    heap->arr[heap->size] = value;
    heapifyUp(heap, heap->size);
}

int deleteRoot(Heap *heap) {
    if (heap->size <= 0) {
        fprintf(stderr, "Error: Heap is empty!\n");
        return -1;
    }

    int max = heap->arr[1];
    heap->arr[1] = heap->arr[heap->size];
    heap->size--;
    heapifyDown(heap, 1);
    return max;
}

void traversal(Heap *heap) {
    printf("Heap elements: ");
    for (int i = 1; i <= heap->size; i++) {
        printf("%d, ", heap->arr[i]);
    }
    printf("\n");
}

void destroy(Heap *heap) {
    free(heap->arr);
    free(heap);
}

void heapifyUp(Heap *heap, int index) {
    if (index <= 1)
        return;

    int parent = index / 2;
    if (heap->arr[parent] < heap->arr[index]) {
        int temp = heap->arr[parent];
        heap->arr[parent] = heap->arr[index];
        heap->arr[index] = temp;
        heapifyUp(heap, parent);
    }
}

void heapifyDown(Heap *heap, int index) {
    int left = index * 2;
    int right = index * 2 + 1;
    int largest = index;

    if (left <= heap->size && heap->arr[left] > heap->arr[largest])
        largest = left;

    if (right <= heap->size && heap->arr[right] > heap->arr[largest])
        largest = right;

    if (largest != index) {
        int temp = heap->arr[index];
        heap->arr[index] = heap->arr[largest];
        heap->arr[largest] = temp;
        heapifyDown(heap, largest);
    }
}

int main() {
    Heap *heap = create();

    insert(heap, 10);
    insert(heap, 20);
    insert(heap, 15);
    insert(heap, 30);
    insert(heap, 40);

    printf("After inserting elements:\n");
    traversal(heap);

    printf("Extracted max: %d\n", deleteRoot(heap));
    printf("After extracting max:\n");
    traversal(heap);

    printf("Extracted max: %d\n", deleteRoot(heap));
    printf("After extracting max:\n");
    traversal(heap);

    destroy(heap);

    return 0;
}
