#include "MinHeap.h"

#include <stdio.h>

int main(void) {
    MinHeap *heap = create();
    int values[] = {9, 4, 7, 1, 5};
    for (int i = 0; i < 5; i++) {
        insert(heap, values[i]);
    }

    printf("Min : %d\n", getMin(heap));
    printf("Delete :");
    while (!isEmpty(heap)) {
        printf(" %d", deleteMin(heap));
    }
    printf("\n");
    printf("Empty : %d\n", isEmpty(heap));
    printf("Min(empty) : %d\n", getMin(heap));

    int a[] = {4, 3, 2, 6};
    int b[] = {1, 2, 3, 4, 5};
    printf("MergeCost 1 : %lld\n", mergeCost(a, 4));
    printf("MergeCost 2 : %lld\n", mergeCost(b, 5));
    printf("MergeCost 3 : %lld\n", mergeCost(NULL, 0));

    destroy(heap);
    return 0;
}
