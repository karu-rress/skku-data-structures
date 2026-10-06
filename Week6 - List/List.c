#include <assert.h>
#include <stdlib.h>

#include "List.h"

List *create() {
    List *list = (List *)malloc(sizeof(List));
    list->head = NULL;
    list->size = 0;
    return list;
}

List *append(List *list, int data) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    if (list->head == NULL) {
        list->head = node;
    }
    else {
        Node *current = list->head;
        while (current->next != NULL)
            current = current->next;
        current->next = node;
    }
    list->size++;
    return list;
}

List *insert(List *list, int index, int data) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = data;
    if (index == 0) {
        node->next = list->head;
        list->head = node;
    }
    else {
        Node *current = list->head;
        // Navigate to the node in front of the index
        for (int i = 0; i < index - 1; i++)
            current = current->next;
        node->next = current->next;
        current->next = node;
    }
    list->size++;
    return list;
}

List *deleteEntry(List *list, int index) {
    assert(index >= 0 && index < list->size);

    if (index == 0) {
        Node *node = list->head;
        list->head = list->head->next;
        free(node);
    }
    else {
        Node *current = list->head;
        // Navigate to the node in front of the index
        for (int i = 0; i < index - 1; i++)
            current = current->next;
        Node *node = current->next;
        current->next = node->next;
        free(node);
    }
    list->size--;
    return list;
}

int getEntry(List *list, int index) {
    assert(index >= 0 && index < list->size);

    Node *current = list->head;
    // Navigate to the index itself!
    for (int i = 0; i < index; i++)
        current = current->next;
    return current->data;
}

List *update(List *list, int index, int data) {
    Node *current = list->head;
    for (int i = 0; i < index; i++)
        current = current->next;
    current->data = data;
    return list;
}

int size(List *list) {
    return list->size;
}

void destroy(List *list) {
    Node *node = list->head;
    while (node != NULL) {
        Node *next = node->next;
        free(node);
        node = next;
    }
    free(list);
}