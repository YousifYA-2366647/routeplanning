#ifndef A_STAR_C
#define A_STAR_C

#include "A_Star.h"
#include "minheap.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

double heuristic(int node, int target) {
    int x1 = (node-1) % VERTICES_PER_ROW;
    int x2 = (target-1) % VERTICES_PER_ROW;
    int y1 = (node-1) / VERTICES_PER_ROW;
    int y2 = (target-1) / VERTICES_PER_ROW;

    return sqrt(pow(x1-x2, 2) + pow(y1-y2, 2));
}

void relax_a_unidirectional(Graph* graph, MinHeap* heap, double** dist, bool** visited, int curGraphNode, int target) {
    GraphNode* neighbour = graph->adjacencyList[curGraphNode-1];
    
    while (neighbour) {
        /* 
        For each neighbour, if it hasn't been visited yet, check whether the distance from the source
        to this neighbour is shorter through the current node than the already known distance
        If so, update the distances array to contain the new shortest path
        */
        if ((*visited)[neighbour->value-1]) {
            neighbour = neighbour->next;
            continue;
        }
        double weight = neighbour->weight;
        if (weight >= 0 &&
            (*dist)[neighbour->value-1] > (*dist)[curGraphNode-1] + weight) {
            (*dist)[neighbour->value-1] = (*dist)[curGraphNode-1] + weight;

            double priority = (*dist)[neighbour->value-1] + heuristic(neighbour->value, target);
            insert_to_min_heap(heap, priority, neighbour->value);
        }

        // Continue to the next neighbour
        neighbour = neighbour->next;
    }
}

double a_star(Graph* graph, int source, int target, int* visits) {
    int numVertices = graph->numVertices;
    if (source <= 0 || source > numVertices || target <= 0 || target > numVertices) {
        return INFINITY;
    }

    MinHeap* heapq = construct_min_heap(numVertices);

    if (!heapq) {
        printf("Error occurred during memory allocation, terminating");
        return INFINITY;
    }

    double* dist = malloc(numVertices*sizeof(double));
    bool* visitedGraphNodes = malloc(numVertices*sizeof(bool));

    if (!dist || !visitedGraphNodes) {
        free(dist);
        free(visitedGraphNodes);
        printf("Error occurred during memory allocation, terminating");
        return INFINITY;
    }

    for (int i = 1; i <= numVertices; i++) {
        // Initialize each distance as infinity, except the source, which is 0
        if (i == source) {
            dist[i-1] = 0;
        }
        else {
            dist[i-1] = INFINITY;
        }
        visitedGraphNodes[i-1] = false;
    }

    // Insert the source into the heap so that it will be the first node to be examined
    insert_to_min_heap(heapq, heuristic(source, target), source);

    while (!empty_heap(heapq)) {
        int curGraphNode = pop_min(heapq);
        visitedGraphNodes[curGraphNode-1] = true;
        (*visits)++;

        // Termination condition, if the target has been visited, then we have found the shortest path to it
        if (curGraphNode == target) {
            // Free allocated resources and return the distance to the target
            free(visitedGraphNodes);
            free_heap(heapq);
            double endDistance = dist[curGraphNode-1];
            free(dist);
            return endDistance;
        }

        relax_a_unidirectional(graph, heapq, &dist, &visitedGraphNodes, curGraphNode, target);
    }

    free(visitedGraphNodes);

    free_heap(heapq);
    free(dist);

    // Return infinity if the target was not reached in the main loop
    return INFINITY;
}

#endif