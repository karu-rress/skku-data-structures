#ifndef _DEQUE_H_
#define _DEQUE_H_

#include <stdbool.h>

#define MAX 100

typedef struct {
    int *items;
    int front;
    int rear;
    int size;
    int capacity;
} Deque;

Deque *create();
void addFront(Deque *dq, int value);
int deleteFront(Deque *dq);
int getFront(Deque *dq);
void addRear(Deque *dq, int value);
int deleteRear(Deque *dq);
int getRear(Deque *dq);
bool isEmpty(Deque *dq);
bool isFull(Deque *dq);
int size(Deque *dq);
void destroy(Deque *dq);

bool isPalindrome(char *str);

#endif