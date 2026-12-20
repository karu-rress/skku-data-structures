#ifndef _TREE_H_
#define _TREE_H_

#define MAX 100

typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *root;
    int size;
    int capacity;
} Tree;

Tree *create();
bool insert(Tree *tree, int key);
bool deleteNode(Tree *tree, int key);
int search(Tree *tree, int key);
void traversal(Tree *tree);
int height(Tree *tree);
void destroy(Tree *tree);

#endif
