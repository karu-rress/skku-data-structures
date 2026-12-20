#include "tree.h"

#include <stdio.h>
#include <stdlib.h>

Tree *create() {
    Tree *tree = malloc(sizeof(*tree));
    tree->root = calloc(MAX + 1, sizeof(*tree->root));
    tree->size = 0;
    tree->capacity = MAX;

    return tree;
}

bool insert(Tree *tree, int key) {
    if (tree == NULL)
        return false;

    if (tree->size >= tree->capacity)
        return false;

    tree->root[++tree->size].key = key;
    return true;
}

bool deleteNode(Tree *tree, int key) {
    if (tree == NULL)
        return false;

    int index = search(tree, key);
    if (index == -1)
        return false;

    for (int i = index; i < tree->size; i++) {
        tree->root[i] = tree->root[i + 1];
    }
    tree->size--;
    return true;
}

int search(Tree *tree, int key) {
    if (tree == NULL)
        return -1;

    for (int i = 1; i <= tree->size; i++) {
        if (tree->root[i].key == key)
            return i;
    }

    return -1;
}

void traversal(Tree *tree) {
    if (tree != NULL) {
        for (int i = 1; i <= tree->size; i++) {
            printf("%d, ", tree->root[i].key);
        }
    }
}

int height(Tree *tree) {
    if (tree == NULL)
        return 0;

    int h = 0;
    int nodes = tree->size;
    while (nodes > 0) {
        h++;
        nodes /= 2;
    }
    return h;
}

void destroy(Tree *tree) {
    if (tree != NULL) {
        free(tree->root);
        free(tree);
    }
}
