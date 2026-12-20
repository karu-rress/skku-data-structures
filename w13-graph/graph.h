#ifndef _GRAPH_H_
#define _GRAPH_H_

#include <stdbool.h>

#define MAX_NODES 100

typedef struct {
    int adjacencyMatrix[MAX_NODES][MAX_NODES];
    bool nodePresent[MAX_NODES];
    char data[MAX_NODES];
} Graph;

Graph *create();
void insertNode(Graph *graph, char data);
void insertEdge(Graph *graph, int from, int to);
void deleteNode(Graph *graph, int nodeIdx);
void deleteEdge(Graph *graph, int from, int to);

int dfs(Graph *graph, int startNode, int targetValue);
int bfs(Graph *graph, int startNode, int targetValue);

#endif
