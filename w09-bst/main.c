#include <stdio.h>

#include "bst.h"

int main() {
    Node *root = create();
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 70);
    root = insert(root, 60);
    root = insert(root, 80);
    root = insert(root, 90);

    printf("키 값들을 순회: ");
    traversal(root);
    printf("\n");
    printf("트리의 높이: %d\n", height(root));

    root = deleteNode(root, 50);
    root = deleteNode(root, 60);
    printf("트리의 높이: %d\n", height(root));
    root = deleteNode(root, 70);
    root = deleteNode(root, 80);
    root = deleteNode(root, 90);
    root = deleteNode(root, 30);
    root = deleteNode(root, 40);
    root = deleteNode(root, 20);
    printf("트리의 높이: %d\n", height(root));

    return 0;
}
