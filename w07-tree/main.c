#include <stdio.h>

#include "tree.h"

int main() {
    Tree *tree = create();
    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 20);
    insert(tree, 40);
    insert(tree, 70);
    insert(tree, 60);
    insert(tree, 80);
    insert(tree, 90);

    printf("키 값들을 순회: ");
    traversal(tree);
    printf("\n");
    printf("트리의 높이: %d\n", height(tree));

    deleteNode(tree, 50);
    deleteNode(tree, 60);
    printf("트리의 높이: %d\n", height(tree));

    destroy(tree);

    return 0;
}
