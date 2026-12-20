#include "graph.h"
#include "../w03-stack/stack.h"
#include "../w04-queue/queue.h"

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

int dfs(Graph *graph, int startNode, int targetValue) {
    if (startNode >= MAX_NODES || !graph->nodePresent[startNode]) {
        return -1; // No such node
    }
    bool visited[MAX_NODES] = {false};
    Stack *stack = createStack();
    push(stack, startNode);
    while (!isEmptyStack(stack)) {
        int current = pop(stack);
        if (!visited[current]) {
            visited[current] = true;
            if (graph->data[current] == targetValue) {
                destroyStack(stack);
                return current; // Found the target
            }
            for (int i = MAX_NODES - 1; i >= 0; i--) {
                if (graph->adjacencyMatrix[current][i] && !visited[i]) {
                    push(stack, i);
                }
            }
        }
    }
    destroyStack(stack);
    return -1; // Target not found
}

int bfs(Graph *graph, int startNode, int targetValue) {
    if (startNode >= MAX_NODES || !graph->nodePresent[startNode]) {
        return -1; // No such node
    }
    bool visited[MAX_NODES] = {false};
    Queue *q = createQueue();
    enqueue(q, startNode);
    while (!isEmptyQueue(q)) {
        int current = dequeue(q);
        if (!visited[current]) {
            visited[current] = true;
            if (graph->data[current] == targetValue) {
                destroyQueue(q);
                return current; // Found the target
            }
            for (int i = 0; i < MAX_NODES; i++) {
                if (graph->adjacencyMatrix[current][i] && !visited[i]) {
                    enqueue(q, i);
                }
            }
        }
    }
    destroyQueue(q);
    return -1; // Target not found
}
