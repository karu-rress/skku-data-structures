#include "Btree.h"

#include <stdio.h>

Node *search(Node *root, int key) {
    int i = 0;
    while (i < root->num_keys && key > root->keys[i]) {
        i++;
    }

    if (key == root->keys[i]) {
        return root;
    }
    if (root->is_leaf) {
        return NULL;
    }
    return search(root->children[i], key);
}

void traversal(Node *root) {
    for (int i = 0; i < root->num_keys; i++) {
        if (root->is_leaf == false) {
            traversal(root->children[i]);
        }
        printf("%d, ", root->keys[i]);
    }
    if (root->is_leaf == false) {
        traversal(root->children[root->num_keys]);
    }
}
