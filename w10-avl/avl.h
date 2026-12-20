#ifndef _AVL_H_
#define _AVL_H_

typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
} Node;

Node *create();
Node *insert(Node *root, int key);
Node *findMin(Node *node);
Node *deleteNode(Node *root, int key);
Node *search(Node *root, int key);
Node *balancing(Node *root);
void traversal(Node *root);
int height(Node *root);
int getBalance(Node *root);
void destroy(Node *root);

Node *rotateRight(Node *root);
Node *rotateLeft(Node *root);

#endif
