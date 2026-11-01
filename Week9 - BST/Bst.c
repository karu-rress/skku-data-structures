#include "Bst.h"

#include <stdio.h>
#include <stdlib.h>

Node *create() {
    return NULL;
}

Node *insert(Node *root, int key) {
    if (root == NULL) {
        root = (Node *)malloc(sizeof(Node));
        root->key = key;
        root->left = NULL;
        root->right = NULL;
        return root;
    }

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);

    return root;
}

Node *findMin(Node *node) {
    Node *current = node;
    while (current != NULL && current->left != NULL) {
        current = current->left;
    }
    return current;
}

Node *deleteNode(Node *root, int key) {
    if (root == NULL)
        return NULL;

    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else {
        Node *node;
        if (root->left == NULL) {
            node = root->right;
            free(root);
            return node;
        }
        else if (root->right == NULL) {
            node = root->left;
            free(root);
            return node;
        }
        node = findMin(root->right);
        root->key = node->key;
        root->right = deleteNode(root->right, node->key);
    }
    return root;
}

Node *search(Node *root, int key) {
    if (root == NULL)
        return NULL;

    if (key < root->key)
        return search(root->left, key);
    else if (key > root->key)
        return search(root->right, key);
    else
        return root;
}

void traversal(Node *root) {
    if (root != NULL) {
        traversal(root->left);
        printf("%d, ", root->key);
        traversal(root->right);
    }
}
int height(Node *root) {
    if (root == NULL)
        return 0;

    int left = height(root->left);
    int right = height(root->right);

    if (left > right)
        return left + 1;
    else
        return right + 1;
}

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
