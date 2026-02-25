#ifndef DIJKSTRA_C
#define DIJKSTRA_C

#include "Dijkstra.h"
#include "minheap.h"
#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

void relax_bidirectional(
    Graph* graphF, Graph* graphB,
    MinHeap* heapF, MinHeap* heapB,
    double** distF, double** distB,
    bool** visitedF, bool** visitedB,
    double* endDistance,
    double forwardMinimalDistance, double backwardMinimalDistance
) {
    if (forwardMinimalDistance <= backwardMinimalDistance) {
        // Get the closest node from the heap
        int forwardCurGraphNode = pop_min(heapF);

        // Flag the node in the forward search as visited
        // this will not be checked again as the shortest path has been found already
        (*visitedF)[forwardCurGraphNode-1] = true;

        // Relax the graph for the forward search
        GraphNode* forwardNeighbour = graphF->adjacencyList[forwardCurGraphNode-1];

        while (forwardNeighbour) {
            // For each neighbour, if not yet visited, check whether the already known path is shorter than the path through the current node
            // If not, then update the distance in the distances array
            double weight = forwardNeighbour->weight;
            if (
                !(*visitedF)[forwardNeighbour->value-1] &&
                weight >= 0 &&
                (*distF)[forwardNeighbour->value-1] > (*distF)[forwardCurGraphNode-1] + weight
            ) {
                (*distF)[forwardNeighbour->value-1] = (*distF)[forwardCurGraphNode-1] + weight;

                if (find_key(heapF, forwardNeighbour->value) != -1) {
                    double oldDistance = get_value(heapF, forwardNeighbour->value);
                    if ((*distF)[forwardNeighbour->value-1] < oldDistance) {
                        decrease_key(heapF, forwardNeighbour->value, oldDistance - (*distF)[forwardNeighbour->value-1]);
                    }
                }
                else {
                    insert_to_min_heap(heapF, (*distF)[forwardNeighbour->value-1], forwardNeighbour->value);
                }
            }

            // If a neighbour in the forward search has been visited in the backward search, it means that a path to the target was found
            // Update the end distance if the path found through this neighbour is shorter than the already known end distance
            if ((*visitedB)[forwardNeighbour->value-1] &&
                weight >= 0 &&
                (*distF)[forwardCurGraphNode-1] + weight + (*distB)[forwardNeighbour->value-1] < (*endDistance))
            {
                (*endDistance) = (*distF)[forwardCurGraphNode-1] + weight + (*distB)[forwardNeighbour->value-1];
            }

            // Go to the next neighbour
            forwardNeighbour = forwardNeighbour->next;
        }
    }
    else {
        // Same as the forward search
        int backwardCurGraphNode = pop_min(heapB);

        // Flag the node in the forward search as visited
        // this will not be checked again as the shortest path has been found already
        (*visitedB)[backwardCurGraphNode-1] = true;

        // Relax the graph for the forward search
        GraphNode* backwardNeighbour = graphB->adjacencyList[backwardCurGraphNode-1];

        while (backwardNeighbour) {
            // For each neighbour, if not yet visited, check whether the already known path is shorter than the path through the current node
            // If not, then update the distance in the distances array
            double weight = backwardNeighbour->weight;
            if (
                !(*visitedB)[backwardNeighbour->value-1] &&
                weight >= 0 &&
                (*distB)[backwardNeighbour->value-1] > (*distB)[backwardCurGraphNode-1] + weight
            ) {
                (*distB)[backwardNeighbour->value-1] = (*distB)[backwardCurGraphNode-1] + weight;

                if (find_key(heapB, backwardNeighbour->value) != -1) {
                    double oldDistance = get_value(heapB, backwardNeighbour->value);
                    if ((*distB)[backwardNeighbour->value-1] < oldDistance) {
                        decrease_key(heapB, backwardNeighbour->value, oldDistance - (*distB)[backwardNeighbour->value-1]);
                    }
                }
                else {
                    insert_to_min_heap(heapB, (*distB)[backwardNeighbour->value-1], backwardNeighbour->value);
                }
            }

            // If a neighbour in the forward search has been visited in the backward search, it means that a path to the target was found
            // Update the end distance if the path found through this neighbour is shorter than the already known end distance
            double possibleEndDistance = (*distB)[backwardNeighbour->value-1] + weight + (*distF)[backwardNeighbour->value-1];

            if ((*visitedF)[backwardNeighbour->value-1] &&
                weight >= 0 &&
                possibleEndDistance < (*endDistance))
            {
                (*endDistance) = possibleEndDistance;
            }

            // Go to the next neighbour
            backwardNeighbour = backwardNeighbour->next;
        }
    }
}

double bidirectional_dijkstra(Graph* graph, int source, int target, int* visits) {
    int vertices = graph->numVertices;
    // Terminate if the source or target are not in the graph
    if (source <= 0 || source > vertices || target <= 0 || target > vertices) {
        return INFINITY;
    }

    // Reverse the graph if it's directed, otherwise use a shared graph for both fronts to avoid overhead
    Graph* backwardGraph = graph->isDirected ? reverse_graph(graph): graph;

    // Create heaps to save which nodes are next, one for the forward search and one for the backward search
    MinHeap* forwardHeapq = construct_min_heap(vertices);
    MinHeap* backwardHeapq = construct_min_heap(vertices);

    if (!forwardHeapq || !backwardHeapq) {
        free_heap(forwardHeapq);
        free_heap(backwardHeapq);
        if (graph->isDirected) {
            free_graph(backwardGraph);
        }
        printf("Error occurred during memory allocation, terminating");
        return INFINITY;
    }

    // Initialize the distance from the source to the target to infinity
    double endDistance = INFINITY;

    // Create arrays to save the known distances to each node, and arrays to flag a node if it has been visited
    double* forwardDist = malloc(vertices*sizeof(double));
    double* backwardDist = malloc(vertices*sizeof(double));

    if (!forwardDist || !backwardDist) {
        free(forwardDist);
        free(backwardDist);
        free_heap(forwardHeapq);
        free_heap(backwardHeapq);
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
        if (graph->isDirected) {
            free_graph(backwardGraph);
        }
        printf("Error occurred during memory allocation, terminating");
        return INFINITY;
    }

    for (int i = 1; i <= vertices; i++) {
        // Initialize each node's distance to infinity, unless it's the search's source for which the distance is 0
        // The graph is 1-indexed, this must be taken into account when indexing arrays, which are 0-indexed;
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
    }

    // Insert each search's source into its respective heap
    insert_to_min_heap(forwardHeapq, 0, source);
    insert_to_min_heap(backwardHeapq, 0, target);

    // Main dijkstra loop
    // Visits the closest node and relaxes the graph from there until one of the heaps is empty
    while (!empty_heap(forwardHeapq) && !empty_heap(backwardHeapq)) {
        double forwardMinimalDistance = peek_min(forwardHeapq);
        double backwardMinimalDistance = peek_min(backwardHeapq);

        // The termination condition
        //
        /* If the distance from the source to the current node in the forward search plus
         the distance from the target to the current node in the backward search is
         at least as big as the known distance between the source and target,
         then the shortest path from the source to the target has been found
        */
        // Every future node that the forward search will look into will be farther from the source than the already visited nodes
        // And the same is true for the backward search
        //printf("best: %.2f, pqf: %.2f, pqb: %.2f\n", endDistance, peek_min(forwardHeapq), peek_min(backwardHeapq));
        if (peek_min(forwardHeapq) + peek_min(backwardHeapq) >= endDistance) {
            // Free the used resources
            free(forwardDist);
            free(backwardDist);

            free(forwardVisitedGraphNodes);
            free(backwardVisitedGraphNodes);

            free_heap(forwardHeapq);
            free_heap(backwardHeapq);

            if (graph->isDirected) {
                free_graph(backwardGraph);
            }

            // Return the final distance from source to target
            return endDistance;
        }

        relax_bidirectional(
            graph, backwardGraph,
            forwardHeapq, backwardHeapq,
            &forwardDist, &backwardDist,
            &forwardVisitedGraphNodes, &backwardVisitedGraphNodes,
            &endDistance,
            forwardMinimalDistance, backwardMinimalDistance
        );
        (*visits)++;
    }

    // If the main loop managed to finish, it means something went wrong as the termination condition was never met
    // This could happen if there exists no path from source to target

    // Free the used resources
    free(forwardDist);
    free(backwardDist);

    free(forwardVisitedGraphNodes);
    free(backwardVisitedGraphNodes);

    free_heap(forwardHeapq);
    free_heap(backwardHeapq);

    if (graph->isDirected) {
        free_graph(backwardGraph);
    }

    return INFINITY;
}

void relax_unidirectional(Graph* graph, MinHeap* heap, double** dist, bool** visited, int curGraphNode) {
    // Flag this node as visited
    (*visited)[curGraphNode-1] = true;

    GraphNode* neighbour = graph->adjacencyList[curGraphNode-1];

    while (neighbour) {
        /*
        For each neighbour, if it hasn't been visited yet, check whether the distance from the source
        to this neighbour is shorter through the current node than the already known distance
        If so, update the distances array to contain the new shortest path
        */
        double weight = neighbour->weight;
        if (!(*visited)[neighbour->value-1] &&
            weight >= 0 &&
            (*dist)[neighbour->value-1] > (*dist)[curGraphNode-1] + weight) {
            (*dist)[neighbour->value-1] = (*dist)[curGraphNode-1] + weight;

            if (find_key(heap, neighbour->value) != -1) {
                double oldDistance = get_value(heap, neighbour->value);
                if ((*dist)[neighbour->value-1] < oldDistance) {
                    decrease_key(heap, neighbour->value, oldDistance - (*dist)[neighbour->value-1]);
                }
            }
            else {
                insert_to_min_heap(heap, (*dist)[neighbour->value-1], neighbour->value);
            }
        }

        // Continue to the next neighbour
        neighbour = neighbour->next;
    }
}

double* dijkstra(Graph* graph, int source) {
    int vertices = graph->numVertices;
    // Terminate if the given source is not in the graph
    if (source <= 0 || source > vertices) {
        return NULL;
    }

    /*
    Create a minheap, a distances array and a visited array
    The minheap will keep which nodes have to be examined next
    The distance array saves the shortest known distance from the source to every other node
    The visited array will flag nodes as visited once they have been passed
    */
    MinHeap* heapq = construct_min_heap(vertices);

    if (!heapq) {
        printf("Error occurred during memory allocation, terminating");
        return NULL;
    }

    double* dist = malloc(vertices*sizeof(double));
    bool* visitedGraphNodes = malloc(vertices*sizeof(bool));

    if (!dist || !visitedGraphNodes) {
        free(dist);
        free(visitedGraphNodes);
        printf("Error occurred during memory allocation, terminating");
        return NULL;
    }

    for (int i = 1; i <= vertices; i++) {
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
    insert_to_min_heap(heapq, 0, source);

    /*
    The main loop
    Retrieves the node from the heap that's the closest to the source and hasn't been visited yet and
    relaxes the graph around this node
    */
    while (!empty_heap(heapq)) {
        // Retrieve the node in the heap with the minimum value, which is the distance from the source to the node in this case
        int curGraphNode = pop_min(heapq);

        relax_unidirectional(graph, heapq, &dist, &visitedGraphNodes, curGraphNode);
    }

    // Free the used resources
    free(visitedGraphNodes);

    free_heap(heapq);

    // Return the distance array
    return dist;
}

double targeted_dijkstra(Graph* graph, int source, int target, int* visits) {
    int vertices = graph->numVertices;
    if (source <= 0 || source > vertices || target <= 0 || target > vertices) {
        return INFINITY;
    }

    MinHeap* heapq = construct_min_heap(vertices);

    if (!heapq) {
        printf("Error occurred during memory allocation, terminating");
        return INFINITY;
    }

    double* dist = malloc(vertices*sizeof(double));
    bool* visitedGraphNodes = malloc(vertices*sizeof(bool));

    if (!dist || !visitedGraphNodes) {
        free(dist);
        free(visitedGraphNodes);
        printf("Error occurred during memory allocation, terminating");
        return INFINITY;
    }

    for (int i = 1; i <= vertices; i++) {
        if (i == source) {
            dist[i-1] = 0;
        }
        else {
            dist[i-1] = INFINITY;
        }
        visitedGraphNodes[i-1] = false;
    }

    insert_to_min_heap(heapq, 0, source);

    while (!empty_heap(heapq)) {
        int curGraphNode = pop_min(heapq);

        // Termination condition, if the target has been visited, then we have found the shortest path to it
        if (curGraphNode == target) {
            // Free allocated resources and return the distance to the target
            free(visitedGraphNodes);
            free_heap(heapq);
            double endDistance = dist[curGraphNode-1];
            free(dist);
            return endDistance;
        }

        relax_unidirectional(graph, heapq, &dist, &visitedGraphNodes, curGraphNode);
        (*visits)++;
    }

    free(visitedGraphNodes);

    free_heap(heapq);
    free(dist);

    // Return infinity if the target was not reached in the main loop
    return INFINITY;
}

#endif