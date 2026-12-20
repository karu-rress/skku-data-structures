#include "btree.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_KEYS (((M + 1) / 2) - 1)

static Node *new_node(bool is_leaf) {
    Node *node = calloc(1, sizeof(*node));
    node->is_leaf = is_leaf;
    return node;
}

static bool insert_recursive(Node *node, int key, int *promoted_key, Node **new_right) {
    int pos = 0;
    Node *right_child = NULL;

    while (pos < node->num_keys && key > node->keys[pos])
        pos++;

    if (!node->is_leaf) {
        int child_promoted;
        Node *child_right = NULL;

        if (!insert_recursive(node->children[pos], key, &child_promoted, &child_right))
            return false;

        key = child_promoted;
        right_child = child_right;
    }

    int old_num_keys = node->num_keys;
    int temp_keys[M];
    Node *temp_children[M + 1] = {NULL};

    size_t elem_size = sizeof(temp_keys[0]);
    size_t children_size = sizeof(temp_children[0]);

    memcpy(temp_keys, node->keys, pos * elem_size);
    temp_keys[pos] = key;

    memcpy(&temp_keys[pos + 1], &node->keys[pos], (old_num_keys - pos) * elem_size);
    memcpy(temp_children, node->children, (old_num_keys + 1) * children_size);
    memcpy(&temp_children[pos + 1], &node->children[pos + 1], (old_num_keys - pos) * children_size);

    temp_children[pos + 1] = right_child;

    int total_keys = old_num_keys + 1;

    if (total_keys < M) { // No overflow
        memcpy(node->keys, temp_keys, total_keys * elem_size);
        memcpy(node->keys + total_keys, temp_keys + total_keys, (M - 1 - total_keys) * elem_size);
        memcpy(node->children, temp_children, (total_keys + 1) * children_size);
        memset(node->children + total_keys + 1, 0, (M - 1 - total_keys) * children_size);

        node->num_keys = total_keys;
        return false;
    }

    /* Split */
    int middle = total_keys / 2;
    int right_num_keys = total_keys - middle - 1;

    Node *right = new_node(node->is_leaf);

    memcpy(node->keys, temp_keys, middle * elem_size);
    memset(node->keys + middle, 0, (M - 1 - middle) * elem_size);
    memcpy(node->children, temp_children, (middle + 1) * children_size);
    memset(node->children + middle + 1, 0, (M - 1 - middle) * children_size);

    node->num_keys = middle;

    memcpy(right->keys, temp_keys + middle + 1, right_num_keys * elem_size);
    right->num_keys = right_num_keys;
    memcpy(right->children, temp_children + middle + 1, (right_num_keys + 1) * children_size);

    *promoted_key = temp_keys[middle];
    *new_right = right;

    return true;
}

static void remove_parent_entry(Node *parent, int key_index,
    int child_index) {
    int old_nkeys = parent->num_keys;

    memcpy(&parent->keys[key_index], &parent->keys[key_index + 1],
        (old_nkeys - key_index - 1) * sizeof(parent->keys[0]));
    memcpy(&parent->children[child_index], &parent->children[child_index + 1],
        (old_nkeys - child_index) * sizeof(parent->children[0]));

    parent->keys[--parent->num_keys] = 0;
    parent->children[old_nkeys] = NULL;
}

static void fix_underflow(Node *parent, int index) {
    Node *child = parent->children[index];
    size_t keysize = sizeof(child->keys[0]);
    size_t childsize = sizeof(child->children[0]);

    if (child->num_keys >= MIN_KEYS) {
        return;
    }

    if (index > 0) { // Borrow from left sibling
        Node *left = parent->children[index - 1];

        if (left->num_keys > MIN_KEYS) {
            for (int i = child->num_keys; i > 0; i--)
                child->keys[i] = child->keys[i - 1];

            if (!child->is_leaf) {
                for (int i = child->num_keys + 1; i > 0; i--)
                    child->children[i] = child->children[i - 1];

                child->children[0] = left->children[left->num_keys];
                left->children[left->num_keys] = NULL;
            }

            child->keys[0] = parent->keys[index - 1];
            parent->keys[index - 1] = left->keys[left->num_keys - 1];

            left->keys[left->num_keys - 1] = 0;

            left->num_keys--;
            child->num_keys++;

            return;
        }
    }

    if (index < parent->num_keys) { // Borrow from right sibling
        Node *right = parent->children[index + 1];

        if (right->num_keys > MIN_KEYS) {
            child->keys[child->num_keys] = parent->keys[index];

            if (!child->is_leaf)
                child->children[child->num_keys + 1] = right->children[0];

            parent->keys[index] = right->keys[0];

            memcpy(right->keys, right->keys + 1, (right->num_keys - 1) * keysize);
            right->keys[right->num_keys - 1] = 0;

            if (!right->is_leaf) {
                memcpy(right->children, right->children + 1, right->num_keys * childsize);
                right->children[right->num_keys] = NULL;
            }

            right->num_keys--;
            child->num_keys++;

            return;
        }
    }

    if (index > 0) { // Merge with left sibling
        Node *left = parent->children[index - 1];
        int left_num_keys = left->num_keys;

        left->keys[left_num_keys] = parent->keys[index - 1];

        memcpy(&left->keys[left_num_keys + 1], child->keys, child->num_keys * keysize);

        if (!child->is_leaf) {
            for (int i = 0; i <= child->num_keys; i++) {
                left->children[left_num_keys + 1 + i] = child->children[i];
            }
        }

        left->num_keys += child->num_keys + 1;

        remove_parent_entry(parent, index - 1, index);

        free(child);
    }

    /* Merge with right sibling */
    else {
        Node *right = parent->children[index + 1];
        int child_num_keys = child->num_keys;

        child->keys[child_num_keys] = parent->keys[index];

        memcpy(&child->keys[child_num_keys + 1], right->keys, right->num_keys * keysize);

        if (!child->is_leaf)
            memcpy(&child->children[child_num_keys + 1], right->children, (right->num_keys + 1) * childsize);

        child->num_keys += right->num_keys + 1;
        remove_parent_entry(parent, index, index + 1);

        free(right);
    }
}

static bool delete_recursive(Node *node, int key) {
    int index = 0;
    size_t keysize = sizeof(node->keys[0]);

    while (index < node->num_keys && key > node->keys[index])
        index++;

    if (index < node->num_keys && key == node->keys[index]) { // Key found
        if (node->is_leaf) { // Leaf node
            memcpy(&node->keys[index], &node->keys[index + 1], (node->num_keys - index - 1) * keysize);

            node->num_keys--;
            node->keys[node->num_keys] = 0;

            return true;
        }

        // Internal node
        Node *successor = node->children[index + 1];

        while (!successor->is_leaf)
            successor = successor->children[0];

        int successor_key = successor->keys[0];
        node->keys[index] = successor_key;

        delete_recursive(node->children[index + 1], successor_key);

        if (node->children[index + 1]->num_keys < MIN_KEYS)
            fix_underflow(node, index + 1);

        return true;
    }

    if (node->is_leaf) // Key not found in leaf
        return false;

    // Continue searching
    bool deleted = delete_recursive(node->children[index], key);

    if (deleted && node->children[index]->num_keys < MIN_KEYS)
        fix_underflow(node, index);

    return deleted;
}

Node *create() {
    return NULL;
}

Node *insert(Node *root, int key) {
    if (search(root, key) != NULL) {
        return root;
    }

    if (root == NULL) {
        root = new_node(true);
        root->keys[0] = key;
        root->num_keys = 1;
        return root;
    }

    int promoted_key;
    Node *new_right = NULL;

    if (insert_recursive(root, key, &promoted_key, &new_right)) {
        Node *new_root = new_node(false);

        new_root->keys[0] = promoted_key;
        new_root->num_keys = 1;

        new_root->children[0] = root;
        new_root->children[1] = new_right;

        root = new_root;
    }

    return root;
}

Node *deleteNode(Node *root, int key) {
    if (root == NULL)
        return NULL;

    if (!delete_recursive(root, key))
        return root;

    /* Root adjustment */
    if (root->num_keys == 0) {
        Node *old_root = root;

        root = (root->is_leaf) ? NULL : root->children[0];
        free(old_root);
    }

    return root;
}

Node *search(Node *root, int key) {
    while (root != NULL) {
        int i = 0;
        while (i < root->num_keys && key > root->keys[i])
            i++;

        if (i < root->num_keys && key == root->keys[i])
            return root;

        if (root->is_leaf)
            return NULL;

        root = root->children[i];
    }

    return NULL;
}

void traversal(Node *root) {
    if (root == NULL)
        return;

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
