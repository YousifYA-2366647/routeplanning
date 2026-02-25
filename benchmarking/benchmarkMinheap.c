#ifndef BENCHMARKMINHEAP_C
#define BENCHMARKMINHEAP_C

#include "general.h"
#include "benchmarkMinHeap.h"
#include "../minheapImplementation/Dijkstra.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

void targeted_dijkstra_benchmark(int iterations, int* vertBenchmarks, int* edgeBenchmarks, int benchLength) {
    Stats* timeResults = malloc(benchLength*sizeof(struct Stats));
    Stats* visitResults = malloc(benchLength*sizeof(struct Stats));
    for (int i = 0; i < benchLength; i++) {
        double* times = malloc(iterations*sizeof(double));
        int* visits = malloc(iterations*sizeof(int));
        double timeSum = 0;
        int visitSum = 0;
        vertAmount = vertBenchmarks[i];
        edgeAmount = edgeBenchmarks[i];
        Graph* graph = create_graph(vertAmount, false);
        load_random_connected_graph(graph, 0.5f);

        int pre = 0;

        targeted_dijkstra(graph, 1, 2, &pre);

        printf("For sizes: V=%d E=%d\n", vertAmount, edgeAmount);

        for (int j = 0; j < iterations; j++) {
            int source = vertAmount * (0.15 + 0.10 * rand() / RAND_MAX);
            int target = vertAmount * (0.75 + 0.10 * rand() / RAND_MAX);
            int visit = 0;
            clock_t start = clock();

            targeted_dijkstra(graph, source, target, &visit);

            clock_t end = clock();

            double timeSpent = (double)(end-start)/(CLOCKS_PER_SEC);
            printf("it took %f seconds and %d visits to find the path between %d and %d\n", timeSpent, visit, source, target);
            times[j] = timeSpent;
            visits[j] = visit;
            timeSum += timeSpent;
            visitSum += visit;
        }

        //print_graph(graph);
        free_graph(graph);

        double timeMean = timeSum/iterations;
        timeResults[i].mu = timeMean;

        double timeVar = 0;
        for (int j = 0; j < iterations; j++) {
            double diff = times[j]-timeMean;
            timeVar += diff*diff;
        }
        timeVar /= iterations;
        timeResults[i].var = timeVar;
        timeResults[i].std = sqrt(timeVar);

        double visitMean = (double)visitSum/iterations;
        visitResults[i].mu = visitMean;

        double visitVar = 0;
        for (int j = 0; j < iterations; j++) {
            double diff = visits[j]-visitMean;
            visitVar += diff*diff;
        }
        visitVar /= iterations;
        visitResults[i].var = visitVar;
        visitResults[i].std = sqrt(visitVar);

        printf("Average time taken to find the path in a graph of V=%d and E=%d: %f sec\n", vertAmount, edgeAmount, timeMean);
        printf("Average visits done to find the path in a graph of V=%d and E=%d: %d visits\n\n", vertAmount, edgeAmount, visitSum/iterations);

        free(times);
        free(visits);
    }

    printf("Average times:\n");
    for (int i = 0; i < benchLength; i++) {
        printf(
            "for sizes V=%d and E=%d (mean: %f seconds; variance: %f seconds; standard deviation: %f seconds)\n",
            vertBenchmarks[i],
            edgeBenchmarks[i], 
            timeResults[i].mu, 
            timeResults[i].var, 
            timeResults[i].std
        );
    }

    printf("Average visits:\n");
    for (int i = 0; i < benchLength; i++) {
        printf(
            "for sizes V=%d and E=%d (mean: %f visits; variance: %f visits; standard deviation: %f visits)\n",
            vertBenchmarks[i],
            edgeBenchmarks[i], 
            visitResults[i].mu, 
            visitResults[i].var, 
            visitResults[i].std
        );
    }

    free(timeResults);
    free(visitResults);
}

void bidirectional_dijkstra_benchmark(int iterations, int* vertBenchmarks, int* edgeBenchmarks, int benchLength) {
    Stats* timeResults = malloc(benchLength*sizeof(struct Stats));
    Stats* visitResults = malloc(benchLength*sizeof(struct Stats));
    for (int i = 0; i < benchLength; i++) {
        double* times = malloc(iterations*sizeof(double));
        int* visits = malloc(iterations*sizeof(int));
        double timeSum = 0;
        int visitSum = 0;
        vertAmount = vertBenchmarks[i];
        edgeAmount = edgeBenchmarks[i];
        Graph* graph = create_graph(vertAmount, false);
        load_random_connected_graph(graph, 0.5f);

        int pre = 0;

        bidirectional_dijkstra(graph, 1, 2, &pre);

        printf("For sizes: V=%d E=%d\n", vertAmount, edgeAmount);

        for (int j = 0; j < iterations; j++) {
            int source = vertAmount * (0.15 + 0.10 * rand() / RAND_MAX);
            int target = vertAmount * (0.75 + 0.10 * rand() / RAND_MAX);
            int visit = 0;
            clock_t start = clock();

            bidirectional_dijkstra(graph, source, target, &visit);

            clock_t end = clock();

            double timeSpent = (double)(end-start)/(CLOCKS_PER_SEC);
            printf("it took %f seconds and %d visits to find the path between %d and %d\n", timeSpent, visit, source, target);
            times[j] = timeSpent;
            visits[j] = visit;
            timeSum += timeSpent;
            visitSum += visit;
        }

        //print_graph(graph);
        free_graph(graph);

        double timeMean = timeSum/iterations;
        timeResults[i].mu = timeMean;

        double timeVar = 0;
        for (int j = 0; j < iterations; j++) {
            double diff = times[j]-timeMean;
            timeVar += diff*diff;
        }
        timeVar /= iterations;
        timeResults[i].var = timeVar;
        timeResults[i].std = sqrt(timeVar);

        double visitMean = (double)visitSum/iterations;
        visitResults[i].mu = visitMean;

        double visitVar = 0;
        for (int j = 0; j < iterations; j++) {
            double diff = visits[j]-visitMean;
            visitVar += diff*diff;
        }
        visitVar /= iterations;
        visitResults[i].var = visitVar;
        visitResults[i].std = sqrt(visitVar);

        printf("Average time taken to find the path in a graph of V=%d and E=%d: %f sec\n", vertAmount, edgeAmount, timeMean);
        printf("Average visits done to find the path in a graph of V=%d and E=%d: %d visits\n\n", vertAmount, edgeAmount, visitSum/iterations);

        free(times);
        free(visits);
    }

    printf("Average times:\n");
    for (int i = 0; i < benchLength; i++) {
        printf(
            "for sizes V=%d and E=%d (mean: %f seconds; variance: %f seconds; standard deviation: %f seconds)\n",
            vertBenchmarks[i],
            edgeBenchmarks[i], 
            timeResults[i].mu, 
            timeResults[i].var, 
            timeResults[i].std
        );
    }

    printf("Average visits:\n");
    for (int i = 0; i < benchLength; i++) {
        printf(
            "for sizes V=%d and E=%d (mean: %f visits; variance: %f visits; standard deviation: %f visits)\n",
            vertBenchmarks[i],
            edgeBenchmarks[i], 
            visitResults[i].mu, 
            visitResults[i].var, 
            visitResults[i].std
        );
    }

    free(timeResults);
    free(visitResults);
}

#endif