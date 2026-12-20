#ifndef _LIST_H_
#define _LIST_H_

typedef struct tagNode {
    int data;
    struct tagNode *next;
} Node;

typedef struct {
    Node *head;
    int size;
} List;

List *create();
List *append(List *list, int data);
List *insert(List *list, int index, int data);
List *deleteEntry(List *list, int index);
int getEntry(List *list, int index);
List *update(List *list, int index, int data);
int size(List *list);
void destroy(List *list);

#endif
