#ifndef _HASH_TABLE_H_
#define _HASH_TABLE_H_

#include <stdbool.h>

#define M 10

typedef struct {
    int key[M];
    int value[M];
    bool occupied[M];
} HashTable;

int hash(int x);

#endif
