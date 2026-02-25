#ifndef DIJKSTRA_C
#define DIJKSTRA_C

#include "Dijkstra.h"
#include "fibHeap.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

double bidirectional_dijkstra(Graph* graph, int source, int target, int* visits) {
    int vertices = graph->numVertices;
    if (source <= 0 || source > vertices || target <= 0 || target > vertices) {
        return INFINITY;
    }

    Graph* backwardGraph = graph->isDirected ? reverse_graph(graph): graph;

    FibHeap* forwardHeapq = create_heap();
    FibHeap* backwardHeapq = create_heap();

    if (!forwardHeapq || !backwardHeapq) {
        free_heap(forwardHeapq);
        free_heap(backwardHeapq);
        if (graph->isDirected) {
            free_graph(backwardGraph);
        }
        printf("Error occurred during memory allocation, terminating");
        return INFINITY;
    }

    double endDistance = INFINITY;

    double* forwardDist = malloc(vertices*sizeof(double));
    double* backwardDist = malloc(vertices*sizeof(double));
    Node** forwardHeapNodes = malloc(vertices * sizeof(Node*));
    Node** backwardHeapNodes = malloc(vertices*sizeof(Node*));

    if (!forwardDist || !backwardDist || !forwardHeapNodes || !backwardHeapNodes) {
        free(forwardDist);
        free(backwardDist);
        free_heap(forwardHeapq);
        free_heap(backwardHeapq);
        free(forwardHeapNodes);
        free(backwardHeapNodes);
        if (graph->isDirected) {
            free_graph(backwardGraph);
        }
        printf("Error occurred during memory allocation, terminating");
        return INFINITY;
    }

    bool* forwardVisitedGraphNodes = malloc(vertices*sizeof(bool));
    bool* backwardVisitedGraphNodes = malloc(vertices*sizeof(bool));

    if (!forwardVisitedGraphNodes || !backwardVisitedGraphNodes) {
        free(forwardVisitedGraphNodes);
        free(backwardVisitedGraphNodes);
        free(forwardDist);
        free(backwardDist);
        free_heap(forwardHeapq);
        free_heap(backwardHeapq);
        free(forwardHeapNodes);
        free(backwardHeapNodes);
        if (graph->isDirected) {
            free_graph(backwardGraph);
        }
        printf("Error occurred during memory allocation, terminating");
        return INFINITY;
    }

    for (int i = 1; i <= vertices; i++) {
        if (i == source) {
            forwardDist[i-1] = 0;
        }
        else {
            forwardDist[i-1] = INFINITY;
        }
        if (i == target) {
            backwardDist[i-1] = 0;
        }
        else {
            backwardDist[i-1] = INFINITY;
        }
        forwardVisitedGraphNodes[i-1] = false;
        backwardVisitedGraphNodes[i-1] = false;
        forwardHeapNodes[i-1] = NULL;
        backwardHeapNodes[i-1] = NULL;
    }

    forwardHeapNodes[source-1] = insert(forwardHeapq, source, 0);
    backwardHeapNodes[target-1] = insert(backwardHeapq, target, 0);

    while (!empty_heap(forwardHeapq) && !empty_heap(backwardHeapq)) {
        double forwardMinimalDistance = peek_min(forwardHeapq);
        double backwardMinimalDistance = peek_min(backwardHeapq);

        if (peek_min(forwardHeapq) + peek_min(backwardHeapq) >= endDistance) {
            free(forwardDist);
            free(backwardDist);

            free(forwardVisitedGraphNodes);
            free(backwardVisitedGraphNodes);

            free_heap(forwardHeapq);
            free_heap(backwardHeapq);

            if (graph->isDirected) {
                free_graph(backwardGraph);
            }

            return endDistance;
        }

        if (forwardMinimalDistance <= backwardMinimalDistance) {
            Node* minNode = extract_min(forwardHeapq);
            int nodeKey = minNode->key;
            
            if (forwardVisitedGraphNodes[nodeKey-1])
                continue;
            
            forwardVisitedGraphNodes[nodeKey-1] = true;
            GraphNode* neighbour = graph->adjacencyList[nodeKey-1];

            while (neighbour) {
                int value = neighbour->value;
                double weight = neighbour->weight;

                if (
                    !forwardVisitedGraphNodes[value-1] &&
                    weight >= 0 &&
                    forwardDist[value-1] > forwardDist[nodeKey-1] + weight
                ) {
                    double oldDistance = forwardDist[nodeKey-1];
                    forwardDist[value-1] = forwardDist[nodeKey-1] + weight;

                    if (forwardHeapNodes[value-1]) {
                        decrease_key(forwardHeapq, forwardHeapNodes[value-1], forwardDist[value-1]);
                    }
                }

                if (backwardVisitedGraphNodes[value-1]) {
                    double newEndDist = forwardDist[nodeKey-1] + weight + backwardDist[value-1];
                    if (newEndDist < endDistance) {
                        endDistance = newEndDist;
                    }
                } 

                neighbour = neighbour->next;
            }
        }
        else {
            Node* minNode = extract_min(backwardHeapq);
            int nodeKey = minNode->key;
            
            if (backwardVisitedGraphNodes[nodeKey-1])
                continue;
            
            backwardVisitedGraphNodes[nodeKey-1] = true;
            GraphNode* neighbour = backwardGraph->adjacencyList[nodeKey-1];

            while (neighbour) {
                int value = neighbour->value;
                int weight = neighbour->weight;

                if (weight < 0) {
                    neighbour = neighbour->next;
                    continue;
                }

                double newDist = backwardDist[nodeKey-1] + weight;

                if (newDist < backwardDist[value-1]) {
                    backwardDist[value-1] = newDist;

                    if (backwardHeapNodes[value-1] == NULL) {
                        backwardHeapNodes[value-1] = insert(backwardHeapq, value, newDist);
                    }
                    else {
                        decrease_key(backwardHeapq, backwardHeapNodes[value-1], newDist);
                    }
                }

                if (forwardVisitedGraphNodes[value-1]) {
                    double newEndDist = backwardDist[nodeKey-1] + weight + forwardDist[value-1];
                    if (newEndDist < endDistance) {
                        endDistance = newEndDist;
                    }
                } 

                neighbour = neighbour->next;
            }
        }

        (*visits)++;
    }

    free(forwardDist);
    free(backwardDist);
    free(forwardHeapNodes);
    free(backwardHeapNodes);

    free(forwardVisitedGraphNodes);
    free(backwardVisitedGraphNodes);

    free_heap(forwardHeapq);
    free_heap(backwardHeapq);

    if (graph->isDirected) {
        free_graph(backwardGraph);
    }

    return INFINITY;
}

double* dijkstra(Graph* graph, int source) {
    int vertices = graph->numVertices;

    FibHeap* heapq = create_heap();

    double* dist = malloc(vertices * sizeof(double));
    bool* visited = malloc(vertices * sizeof(bool));
    Node** heapNodes = malloc(vertices * sizeof(Node*));

    for (int i = 0; i < vertices; i++) {
        dist[i] = INFINITY;
        visited[i] = false;
        heapNodes[i] = NULL;
    }
    dist[source-1] = 0;

    heapNodes[source-1] = insert(heapq, source, 0);
    
    while (!empty_heap(heapq)) {
        Node* minNode = extract_min(heapq);
        int nodeKey = minNode->key;
        visited[nodeKey-1] = true;

        GraphNode* neighbour = graph->adjacencyList[nodeKey-1];

        while (neighbour) {
            double weight = neighbour->weight;
            if (!visited[neighbour->value-1] &&
                weight >= 0 &&
                dist[neighbour->value-1] > dist[nodeKey-1] + weight
            ) {
                dist[neighbour->value-1] = dist[nodeKey-1] + weight;

                if (heapNodes[neighbour->value-1]) {
                    decrease_key(heapq, heapNodes[neighbour->value-1], dist[neighbour->value-1]);
                }
                else {
                    heapNodes[neighbour->value-1] = insert(heapq, neighbour->value, dist[neighbour->value-1]);
                }
            }

            // Continue to the next neighbour
            neighbour = neighbour->next;
        }
    }

    // Free the used resources
    free(visited);
    free(heapNodes);

    free_heap(heapq);

    // Return the distance array
    return dist;
}

double targeted_dijkstra(Graph* graph, int source, int target, int* visits) {
    int vertices = graph->numVertices;

    FibHeap* heapq = create_heap();

    double* dist = malloc(vertices * sizeof(double));
    bool* visited = malloc(vertices * sizeof(bool));
    Node** heapNodes = malloc(vertices * sizeof(Node*));

    for (int i = 0; i < vertices; i++) {
        dist[i] = INFINITY;
        visited[i] = false;
        heapNodes[i] = NULL;
    }
    dist[source-1] = 0;

    heapNodes[source-1] = insert(heapq, source, 0);
    
    while (!empty_heap(heapq)) {
        Node* minNode = extract_min(heapq);
        int nodeKey = minNode->key;
        visited[nodeKey-1] = true;

        // Termination condition, if the target has been visited, then we have found the shortest path to it
        if (nodeKey == target) {
            // Free allocated resources and return the distance to the target
            free(visited);
            free_heap(heapq);
            free(heapNodes);
            double endDistance = dist[nodeKey-1];
            free(dist);
            return endDistance;
        }

        GraphNode* neighbour = graph->adjacencyList[nodeKey-1];

        while (neighbour) {
            double weight = neighbour->weight;
            if (!visited[neighbour->value-1] &&
                weight >= 0 &&
                dist[neighbour->value-1] > dist[nodeKey-1] + weight
            ) {
                dist[neighbour->value-1] = dist[nodeKey-1] + weight;

                if (heapNodes[neighbour->value-1]) {
                    decrease_key(heapq, heapNodes[neighbour->value-1], dist[neighbour->value-1]);
                }
                else {
                    heapNodes[neighbour->value-1] = insert(heapq, neighbour->value, dist[neighbour->value-1]);
                }
            }

            // Continue to the next neighbour
            neighbour = neighbour->next;
        }
        (*visits)++;
    }

    // Free the used resources
    free(visited);
    free(heapNodes);

    free_heap(heapq);

    // Return infinity if the target was not reached in the main loop
    return INFINITY;
}

#endif