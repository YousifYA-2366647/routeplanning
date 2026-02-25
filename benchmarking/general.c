#ifndef GENERAL_C
#define GENERAL_C

#include "general.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

void print_graph(Graph* graph) {
    printf("%d\n", graph->numVertices);
    for (int i = 0; i < vertAmount; i++) {
        GraphNode* neighbour = graph->adjacencyList[i];
        while (neighbour) {
            printf("%d %d\n", i+1, neighbour->value);
            neighbour = neighbour->next;
        }
    }
}

void graph_generation_benchmark(int iterations, int* vertBenchmarks, int* edgeBenchmarks, int benchLength) {
    Stats* results = malloc(benchLength*sizeof(struct Stats));
    for (int i = 0; i < benchLength; i++) {
        double* times = malloc(iterations*sizeof(double));
        double sum = 0;
        vertAmount = vertBenchmarks[i];
        edgeAmount = edgeBenchmarks[i];

        printf("For sizes: V=%d E=%d\n", vertAmount, edgeAmount);

        for (int j = 0; j < iterations; j++) {
            Graph* graph = create_graph(vertAmount, false);
            clock_t start = clock();

            load_random_connected_graph(graph, 1.0f);

            clock_t end = clock();

            double timeSpent = (double)(end-start)/(CLOCKS_PER_SEC);
            printf("it took %f seconds to generate the graph\n", timeSpent);
            times[j] = timeSpent;
            sum += timeSpent;

            //print_graph(graph);
            free_graph(graph);
        }

        double mean = sum/iterations;
        results[i].mu = mean;

        double var = 0;
        for (int j = 0; j < iterations; j++) {
            double diff = times[j]-mean;
            var += diff*diff;
        }
        var /= iterations;
        results[i].var = var;
        results[i].std = sqrt(var);
        printf("Average time taken to generate a random graph of V=%d and E=%d: %f sec\n\n", vertAmount, edgeAmount, sum/iterations);

        free(times);
    }

    printf("Average times:\n");
    for (int i = 0; i < benchLength; i++) {
        printf(
            "for sizes V=%d and E=%d (mean: %f seconds; variance: %f seconds; standard deviation: %f seconds)\n",
            vertBenchmarks[i],
            edgeBenchmarks[i], 
            results[i].mu, 
            results[i].var, 
            results[i].std
        );
    }

    free(results);

    // double classic_sum = 0;
    // for (int i = 0; i < iterations; i++) {
    //     Graph* graph = create_graph(AMOUNT_OF_VERTICES, false);
    //     clock_t start = clock();

    //     load_random_connected_graph_classic(graph);

    //     clock_t end = clock();

    //     double timeSpent = (double)(end-start)/(CLOCKS_PER_SEC);
    //     printf("it took %f seconds to generate the graph in a classic manner\n", timeSpent);
    //     classic_sum += timeSpent;
    //     free_graph(graph);
    // }

    // printf("Average time taken to generate a random graph: %f\n", classic_sum/iterations);
}

#endif