#include "hash_table.h"

int hash(int x) {
    return x % M;
}

bool insert(HashTable *H, int key, int value) {
    for (int i = 0; i < M; i++) {
        int idx = (hash(key) + i) % M;
        if (H->occupied[idx] == false) {
            H->key[idx] = key;
            H->value[idx] = value;
            H->occupied[idx] = true;
            return true;
        }
        if (H->key[idx] == key) {
            H->value[idx] = value;
            return true;
        }
    }
    return false;
}

int search(HashTable *H, int key) {
    for (int i = 0; i < M; i++) {
        int idx = (hash(key) + i) % M;
        if (H->occupied[idx] == false) {
            return -1;
        }
        if (H->key[idx] == key) {
            return H->value[idx];
        }
    }
    return -1;
}
