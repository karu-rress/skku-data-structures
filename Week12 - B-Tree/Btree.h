#ifndef _BTREE_H_
#define _BTREE_H_

#define M 3

typedef struct Node {
    int keys[M - 1];
    struct Node* children[M];
    int num_keys;
    bool is_leaf;
} Node;

Node *search(Node *root, int key);

void traversal(Node *root);

#endif
