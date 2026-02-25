#ifndef GRAPHS_C
#define GRAPHS_C

#include "graphs.h"
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdio.h>

int vertAmount = AMOUNT_OF_VERTICES;
int edgeAmount = AMOUNT_OF_EDGES;
int operations = 0;

GraphNode* create_node(int value) {
    GraphNode* newGraphNode = malloc(sizeof(GraphNode));

    if (newGraphNode == NULL) {
        return NULL;
    }

    newGraphNode->value = value;
    newGraphNode->weight = INFINITY;
    newGraphNode->next = NULL;

    return newGraphNode;
}

Graph* create_graph(int amountOfVertices, bool isDirected) {
    Graph* graph = malloc(sizeof(Graph));

    graph->numVertices = amountOfVertices;
    graph->adjacencyList = malloc(amountOfVertices*sizeof(GraphNode*));

    for (int i = 0; i < graph->numVertices; i++) {
        graph->adjacencyList[i] = NULL;
    }

    graph->isDirected = isDirected;

    return graph;
}

Graph* reverse_graph(const Graph* graph) {
    if (!graph || !graph->adjacencyList) {
        return NULL;
    }

    int vertices = graph->numVertices;
    Graph* reversed = malloc(sizeof(Graph));
    if (!reversed) {
        return NULL;
    }

    reversed->numVertices = vertices;
    reversed->adjacencyList = calloc(vertices, sizeof(GraphNode*));
    if (!reversed->adjacencyList) {
        free(reversed);
        return NULL;
    }

    reversed->isDirected = true;
    for (int i = 1; i <= vertices; i++) {
        GraphNode* curGraphNode = graph->adjacencyList[i-1];
        while (curGraphNode) {
            int val = curGraphNode->value;
            double weight = curGraphNode->weight;

            add_edge(reversed, val, i, weight);

            curGraphNode = curGraphNode->next;
        }
    }
    reversed->isDirected = graph->isDirected;

    return reversed;
}

void add_edge(Graph* graph, int source, int target, double weight) {
    if (graph == NULL || graph->adjacencyList == NULL) {
        return;
    }

    GraphNode* connection = create_node(target);

    if (connection == NULL) {
        return;
    }

    connection->weight = weight;
    connection->next = graph->adjacencyList[source-1];
    graph->adjacencyList[source-1] = connection;
    operations++;

    if (!graph->isDirected) {
        GraphNode* reverseEdge = create_node(source);

        if (reverseEdge == NULL) {
            return;
        }

        reverseEdge->weight = weight;
        reverseEdge->next = graph->adjacencyList[target-1];
        graph->adjacencyList[target-1] = reverseEdge;
        operations++;
    }
}

void remove_edge(Graph* graph, int source, int target) {
    if (graph == NULL || graph->adjacencyList == NULL) {
        return;
    }

    graph->adjacencyList[source-1]->weight = 0;
    graph->adjacencyList[source-1]->next = NULL;

    if (graph->isDirected) {
        graph->adjacencyList[target - 1]->weight = 0;
        graph->adjacencyList[target-1]->next = NULL;
    }
}

bool edge_exists(Graph* graph, int source, int target) {
    if (graph == NULL || graph->adjacencyList == NULL) {
        return false;
    }
    GraphNode* neighbour = graph->adjacencyList[source-1];
    while (neighbour) {
        operations++;
        if (neighbour->value == target) {
            return true;
        }
        neighbour = neighbour->next;
    }
    return false;
}

Edge create_connection(int node1, int node2, double weight) {
    Edge connection;
    connection.node1 = node1;
    connection.node2 = node2;
    connection.weight = weight;

    return connection;
}

// int* get_connections(Edge edges[], int amountOfEdges, int vertex, int* amountOfNeighbours) {
//     int capacity = 4;
//     int* connections = malloc(capacity*sizeof(int));
//     int index = 0;
//     for (int i = 0; i < amountOfEdges; i++) {
//         if (edges[i].node1 == vertex) {
//             connections[index] = edges[i].node2;
//             (*amountOfNeighbours)++;
//             index++;
//         }
//         else if (edges[i].node2 == vertex) {
//             connections[index] = edges[i].node1;
//             (*amountOfNeighbours)++;
//             index++;
//         }
//         if (index >= capacity) {
//             capacity *= 2;
//             connections = realloc(connections, capacity*sizeof(int));
//         }
//     }
//
//     connections = realloc(connections, (*amountOfNeighbours)*sizeof(int));
//     return connections;
// }

double get_edge_weight(Edge edges[], int amountOfEdges, int source, int target) {
    for (int i = 0; i < amountOfEdges; i++) {
        if ((edges[i].node1 == source && edges[i].node2 == target) ||
            (edges[i].node1 == target && edges[i].node2 == source)) {
                return edges[i].weight;
            }
    }
    return -1;
}

void free_graph(Graph* graph) {
    if (!graph) {
        return;
    }
    if (graph->adjacencyList) {
        for (int i = 0; i < graph->numVertices; i++) {
            GraphNode* curGraphNode = graph->adjacencyList[i];
            while (curGraphNode) {
                GraphNode* temp = curGraphNode;
                curGraphNode = curGraphNode->next;
                free(temp);
            }
        }
        free(graph->adjacencyList);
    }
    free(graph);
}

static void shuffle(int* list, int length) {
    for (int i = 0; i < length; i++) {
        int index = rand()%length;
        int temp = list[i];
        operations++;
        list[i] = list[index];
        operations++;
        list[index] = temp;
        operations++;
    }
}

static void lettuce_connect(Graph* graph, int* vertices, int* index, int offset, bool checkExist) {
    int n = graph->numVertices;
    for (int i = 0; i < n; i++) {
        int vert1 = vertices[i];
        int vert2 = vertices[(i+offset)%n];
        if (checkExist && edge_exists(graph, vert1, vert2)) {
            continue;
        }
        add_edge(
            graph,
            vert1,
            vert2,
            vert1+vert2 / (float)(vert1*vert2)
        );
        (*index)++;
        if ((*index) >= edgeAmount) {
            break;
        }
    }
}

void load_random_connected_graph(Graph* graph) {
    if (edgeAmount < vertAmount) {
        return;
    }

    int n = graph->numVertices;
    int* vertices = malloc(n * sizeof(int));

    if (!vertices) {
        return;
    }

    for (int i = 0; i < n; i++) {
        vertices[i] = i + 1;
    }

    srand(time(NULL));
    operations = 0;
    int index = 0;
    int bound = log2(vertAmount);
    while(index < edgeAmount) {
        shuffle(vertices, n);
        bool checkExist = index != 0;
        for (int i = 1; i <= bound; i++) {
            lettuce_connect(graph, vertices, &index, i, checkExist);
            if (index >= edgeAmount) {
                break;
            }
        }
    }

    free(vertices);
}

void load_graph_watts_strogatz(Graph* graph, int degree, float prob) {
    int* vertices = malloc(vertAmount * sizeof(int));

    if (!vertices) {
        return;
    }

    for (int i = 0; i < vertAmount; i++) {
        vertices[i] = i + 1;
    }
    
    srand(time(NULL));
    operations = 0;
    int index = 0;
    int leftBound = degree / 2;
    int rightBound = degree - leftBound;

    for (int k = -leftBound; k <= rightBound; k++) {
        if (k == 0) continue;

        int n = graph->numVertices;
        for (int i = 0; i < n; i++) {
            int vert1 = vertices[i];
            int vert2Index = i+k < 0 ? (n+i+k)%n: (i+k)%n;
            int vert2 = ((float)rand() / (float)RAND_MAX) > prob ? vertices[vert2Index]: vertices[rand() % vertAmount];
            if (edge_exists(graph, vert1, vert2)) {
                continue;
            }
            add_edge(
                graph,
                vert1,
                vert2,
                sqrt((double)vert1*(double)vert1 + (double)vert2*(double)vert2)
            );
            index++;
        }
    }

    edgeAmount = index;

    free(vertices);
}

void load_random_connected_graph_classic(Graph* graph) {
    if (AMOUNT_OF_EDGES < AMOUNT_OF_VERTICES) {
        return;
    }

    int* vertices = malloc(AMOUNT_OF_VERTICES * sizeof(int));

    if (!vertices) {
        return;
    }

    for (int i = 0; i < AMOUNT_OF_VERTICES; i++) {
        vertices[i] = i + 1;
    }

    srand(time(NULL));

    int index = 0;

    shuffle(vertices, AMOUNT_OF_VERTICES);
    for (int i = 0; i < AMOUNT_OF_VERTICES; i++) {
        int vert1 = vertices[i];
        int vert2 = vertices[(i+1) % AMOUNT_OF_VERTICES];
        if (edge_exists(graph, vert1, vert2)) {
            continue;
        }
        add_edge(
            graph,
            vert1,
            vert2,
            sqrt(vert1*vert1 + vert2*vert2)
        );
        index++;
        if (index >= AMOUNT_OF_EDGES) {
            break;
        }
    }
    if (index >= AMOUNT_OF_EDGES) {
        free(vertices);
        return;
    }
    for (int i = 0; i < AMOUNT_OF_VERTICES; i++) {
        int vert1 = vertices[i];
        int vert2 = vertices[(i+2) % AMOUNT_OF_VERTICES];
        if (edge_exists(graph, vert1, vert2)) {
            continue;
        }
        add_edge(
            graph,
            vert1,
            vert2,
            (double)rand() / RAND_MAX * ((vert1 - vert2 < 0) ? -(vert1-vert2) : vert1-vert2)
        );
        index++;
        if (index >= AMOUNT_OF_EDGES) {
            break;
        }
    }

    while (index < AMOUNT_OF_EDGES) {
        int vert1 = rand()%graph->numVertices;
        int vert2;
        if (vert1 == 0) {
            vert1 = 1;
        }

        do {
            vert2 = rand()%graph->numVertices;
            if (vert2 == 0) {
                vert2 = 1;
            }
        } while (vert1 == vert2 || edge_exists(graph, vert1, vert2));

        add_edge(graph, vert1, vert2, (double)rand()/(double)abs(vert1-vert2));
        index++;
    }

    free(vertices);
}

void load_known_graph(Graph* graph) {
    add_edge(graph, 1, 11, 3.0f);
    add_edge(graph, 1, 12, 4.0f);
    add_edge(graph, 1, 8, 10.0f);
    add_edge(graph, 2, 6, 16.0f);
    add_edge(graph, 2, 3, 1.0f);
    add_edge(graph, 2, 15, 30.0f);
    add_edge(graph, 3, 7, 7.0f);
    add_edge(graph, 3, 13, 13.0f);
    add_edge(graph, 4, 12, 23.0f);
    add_edge(graph, 4, 15, 12.0f);
    add_edge(graph, 5, 14, 7.0f);
    add_edge(graph, 14, 9, 3.0f);
    add_edge(graph, 9, 10, 9.0f);
    add_edge(graph, 10, 13, 13.0f);
}

void load_generated_graph(Graph* graph) {
    add_edge(graph, 1, 2, 5);
    add_edge(graph, 1, 5, 3);
    add_edge(graph, 2, 3, 4);
    add_edge(graph, 2, 6, 7);
    add_edge(graph, 3, 4, 2);
    add_edge(graph, 3, 7, 8);
    add_edge(graph, 4, 8, 6);
    add_edge(graph, 5, 9, 3);
    add_edge(graph, 5, 10, 5);
    add_edge(graph, 6, 11, 4);
    add_edge(graph, 7, 12, 6);
    add_edge(graph, 8, 13, 5);
    add_edge(graph, 9, 14, 2);
    add_edge(graph, 10, 15, 7);
    add_edge(graph, 11, 16, 3);
    add_edge(graph, 12, 17, 6);
    add_edge(graph, 13, 18, 4);
    add_edge(graph, 14, 19, 5);
    add_edge(graph, 15, 20, 3);
    add_edge(graph, 16, 21, 4);
    add_edge(graph, 17, 22, 6);
    add_edge(graph, 18, 23, 7);
    add_edge(graph, 19, 24, 5);
    add_edge(graph, 20, 25, 6);
    add_edge(graph, 21, 26, 3);
    add_edge(graph, 22, 27, 4);
    add_edge(graph, 23, 28, 5);
    add_edge(graph, 24, 29, 2);
    add_edge(graph, 25, 30, 7);
    add_edge(graph, 26, 31, 4);
    add_edge(graph, 27, 32, 6);
    add_edge(graph, 28, 33, 5);
    add_edge(graph, 29, 34, 3);
    add_edge(graph, 30, 35, 2);
    add_edge(graph, 31, 36, 4);
    add_edge(graph, 32, 37, 5);
    add_edge(graph, 33, 38, 6);
    add_edge(graph, 34, 39, 3);
    add_edge(graph, 35, 40, 4);
    add_edge(graph, 36, 41, 5);
    add_edge(graph, 37, 42, 2);
    add_edge(graph, 38, 43, 6);
    add_edge(graph, 39, 44, 3);
    add_edge(graph, 40, 45, 4);
    add_edge(graph, 41, 46, 5);
    add_edge(graph, 42, 47, 6);
    add_edge(graph, 43, 48, 4);
    add_edge(graph, 44, 49, 3);
    add_edge(graph, 45, 50, 7);
    add_edge(graph, 46, 50, 5);
    add_edge(graph, 47, 50, 6);
    add_edge(graph, 48, 50, 4);
    add_edge(graph, 1, 25, 8);
    add_edge(graph, 2, 30, 7);
    add_edge(graph, 5, 35, 3);
    add_edge(graph, 10, 40, 4);
    add_edge(graph, 15, 45, 5);
    add_edge(graph, 20, 50, 6);
    add_edge(graph, 3, 18, 4);
    add_edge(graph, 6, 22, 5);
    add_edge(graph, 8, 28, 3);
    add_edge(graph, 12, 36, 4);
    add_edge(graph, 14, 39, 5);
    add_edge(graph, 17, 43, 6);
    add_edge(graph, 19, 46, 4);
    add_edge(graph, 21, 48, 3);
    add_edge(graph, 23, 50, 5);
    add_edge(graph, 24, 47, 6);
    add_edge(graph, 26, 49, 4);
    add_edge(graph, 27, 50, 7);
}

void load_grid_graph(Graph* graph) {
    for (int i = 1; i <= AMOUNT_OF_VERTICES; i++) {
        if (i % VERTICES_PER_ROW != 0) {
            add_edge(graph, i, i + 1, (double)rand() / RAND_MAX * 100.0);
        }
        if (i + VERTICES_PER_ROW <= AMOUNT_OF_VERTICES) {
            add_edge(graph, i, i + VERTICES_PER_ROW, (double)rand() / RAND_MAX * 100.0);
        }
    }
}

#endif