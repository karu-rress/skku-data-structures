#ifndef _BST_H_
#define _BST_H_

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
void traversal(Node *root);
int height(Node *root);
void destroy(Node *root);

#endif
