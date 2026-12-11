#include "Avl.h"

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

    return balancing(root);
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
    return balancing(root);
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

Node *balancing(Node *root) {
    if (getBalance(root) > 1 && getBalance(root->left) >= 0) {
        return rotateRight(root);
    }
    else if (getBalance(root) > 1 && getBalance(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    else if (getBalance(root) < -1 && getBalance(root->right) <= 0) {
        return rotateLeft(root);
    }
    else if (getBalance(root) < -1 && getBalance(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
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

int getBalance(Node *root) {
    if (root == NULL)
        return 0;

    return height(root->left) - height(root->right);
}

Node *rotateRight(Node *root) {
    Node *node1 = root->left;
    Node *node2 = node1->right;

    node1->right = root;
    root->left = node2;
    return node1;
}

Node *rotateLeft(Node *root) {
    Node *node1 = root->right;
    Node *node2 = node1->left;

    node1->left = root;
    root->right = node2;
    return node1;
}

int main() {
    Node *root = create();

    for (int i = 0; i < 8; i++) {
        root = insert(root, i * 10);
        printf("Height : %d\n", height(root));
    }

    Node *node = search(root, 70);
    if (node == NULL)
        printf("Node not found\n");
    else
        printf("Node found: %d\n", node->key);
    return 0;

    printf("Traversal: ");
    traversal(root);
    printf("\n");

    for (int i = 0; i < 8; i++) {
        root = deleteNode(root, i * 10);
        printf("Height : %d\n", height(root));
    }
}
