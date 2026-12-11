#include "Graph.h"

Graph *create() {
    Graph *graph = malloc(sizeof(*graph));
    memset(graph, 0, sizeof(*graph));
    return graph;
}

void insertNode(Graph *graph, char data) {
    int idx = -1;
    for (int i = MAX_NODES - 1; i >= 0; i--) {
        if (graph->nodePresent[i] == false) {
            idx = i;
        }
    }
    if (idx == -1) {
        return;
    }
    graph->nodePresent[idx] = true;
    graph->data[idx] = data;
}



void insertEdge(Graph *graph, int from, int to) {
    if (invalidIndicies(graph, from, to)) {
        return;
    }
    graph->adjacencyMatrix[from][to] = 1;
    if (isUndirected()) {
        graph->adjacencyMatrix[to][from] = 1;
    }
}

void deleteNode(Graph *graph, int nodeIdx) {
    if (invalidIndex(graph, nodeIdx)) {
        return;
    }
    for (int i = 0; i < MAX_NODES; i++) {
        graph->adjacencyMatrix[nodeIdx][i] = 0;
        graph->adjacencyMatrix[i][nodeIdx] = 0;
    }
    graph->nodePresent[nodeIdx] = false;
}

void deleteEdge(Graph *graph, int from, int to) {
    if (invalidIndicies(graph, from, to)) {
        return;
    }
    graph->adjacencyMatrix[from][to] = 0;
    if (isUndirected()) {
        graph->adjacencyMatrix[to][from] = 0;
    }
}
