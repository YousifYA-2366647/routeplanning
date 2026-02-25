#ifndef TESTINGMINHEAP_C
#define TESTINGMINHEAP_C

#include "testingMinheap.h"
#include "../minheapImplementation/Dijkstra.h"
#include "../minheapImplementation/A_Star.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

void ask_for_a_star(Graph* graph) {
    printf("////////// A* //////////\n\n");

    int source;
    int target;

    printf("Give a source between 1 and %d\n> ", AMOUNT_OF_VERTICES);
    scanf("%d", &source);
    printf("Give a target between 1 and %d\n> ", AMOUNT_OF_VERTICES);
    scanf("%d", &target);

    if (source > AMOUNT_OF_VERTICES || source < 1 || target > AMOUNT_OF_VERTICES || target < 1) {
        printf("Can't use not existing node as a source or target\n");
        return;
    }

    int visits = 0;

    clock_t start = clock();

    double distance = a_star(graph, source, target, &visits);

    clock_t end = clock();

    if (distance == INFINITY) {
        printf("No distance was found from node %d to node %d\n", source, target);
        printf("It took %f seconds to try calculating this distance\n\n", (double)(end-start)/(CLOCKS_PER_SEC));
        return;
    }

    printf("Distance from node %d to node %d: %.7f\n", source, target, distance);
    printf("It took %f seconds to calculate this distance and visited %d nodes to find the target\n\n", (double)(end-start)/(CLOCKS_PER_SEC), visits);
}

void ask_for_normal_dijkstra(Graph* graph) {
    printf("////////// Normal Dijkstra //////////\n\n");

    int source;

    printf("Give a source between 1 and %d\n> ", AMOUNT_OF_VERTICES);
    scanf("%d", &source);

    if (source > AMOUNT_OF_VERTICES || source < 1) {
        printf("Can't use not existing node as a source");
        return;
    }

    clock_t start = clock();
    
    double* distance = dijkstra(graph, source);

    clock_t end = clock();

    if (distance != NULL) {
        for (int i = 1; i <= AMOUNT_OF_VERTICES; i++) {
            printf("Distance from node %d to node %d: %.7f\n", source, i, distance[i-1]);
        }
    }
    else {
        printf("Error, no distances were calculated\n");
        return;
    }

    printf("it took %f seconds to calculate this\n\n", (double)(end-start)/CLOCKS_PER_SEC);

    free(distance);
}

void ask_for_targeted_dijkstra(Graph* graph) {
    printf("////////// Targeted Dijkstra //////////\n\n");

    int source;
    int target;

    printf("Give a source between 1 and %d\n> ", AMOUNT_OF_VERTICES);
    scanf("%d", &source);
    printf("Give a target between 1 and %d\n> ", AMOUNT_OF_VERTICES);
    scanf("%d", &target);

    if (source > AMOUNT_OF_VERTICES || source < 1 || target > AMOUNT_OF_VERTICES || target < 1) {
        printf("Can't use not existing node as a source or target\n");
        return;
    }

    int visits = 0;

    clock_t start = clock();

    double distance = targeted_dijkstra(graph, source, target, &visits);

    clock_t end = clock();

    if (distance == INFINITY) {
        printf("No distance was found from node %d to node %d\n", source, target);
        printf("It took %f seconds to try calculating this distance\n\n", (double)(end-start)/(CLOCKS_PER_SEC));
        return;
    }

    printf("Distance from node %d to node %d: %.7f\n", source, target, distance);
    printf("It took %f seconds to calculate this distance and visited %d nodes to find the target\n\n", (double)(end-start)/(CLOCKS_PER_SEC), visits);
}

void ask_for_bidirectional_dijkstra(Graph* graph) {
    printf("////////// Bidirectional Dijkstra //////////\n\n");

    int source;
    int target;

    printf("Give a source between 1 and %d\n> ", AMOUNT_OF_VERTICES);
    scanf("%d", &source);
    printf("Give a target between 1 and %d\n> ", AMOUNT_OF_VERTICES);
    scanf("%d", &target);

    if (source > AMOUNT_OF_VERTICES || source < 1 || target > AMOUNT_OF_VERTICES || target < 1) {
        printf("Can't use not existing node as a source or target\n");
        return;
    }

    int visits = 0;

    clock_t start = clock();
    
    double distance = bidirectional_dijkstra(graph, source, target, &visits);

    clock_t end = clock();
    
    if (distance == INFINITY) {
        printf("No distance was found from node %d to node %d\n", source, target);
        printf("It took %f seconds to try calculating this distance\n\n", (double)(end-start)/(CLOCKS_PER_SEC));
        return;
    }

    printf("Distance from node %d to node %d: %.7f\n", source, target, distance);
    printf("It took %f seconds to calculate this distance and visited %d nodes to find the target\n\n", (double)(end-start)/(CLOCKS_PER_SEC), visits);
}

#endif