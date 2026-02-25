#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#include "benchmarking/benchmarkMinheap.h"
#include "testing/testingMinheap.h"
#include "benchmarking/general.h"

int main(int argc, char* argv[]) {
    //Graph* graph = create_graph(vertAmount, false);

    //load_generated_graph(graph);
    //load_known_graph(graph);
    //load_grid_graph(graph);
    //load_random_connected_graph(graph, 0.1f);
    //load_graph_watts_strogatz(graph, 3, 0.0f);


    // int iterations = 10;

    // for (int i = 0; i < iterations; i++) {
    //     vertAmount = 100 + pow(i, 7);
    //     printf("Amount of vertices: %d\n", vertAmount);

    //     Graph* graph = create_graph(vertAmount, false);

    //     clock_t start = clock();

    //     load_graph_watts_strogatz(graph, 5, 0.1f);

    //     clock_t end = clock();
    //     double timeSpent = (double)(end-start)/(CLOCKS_PER_SEC);
    //     printf("it took %f seconds to generate the watts graph\n", timeSpent);

    //     free_graph(graph);
    // }

    // printf("\n\n");

    // for (int i = 0; i < iterations; i++) {
    //     vertAmount = 100 + pow(i, 7);
    //     edgeAmount = vertAmount * 5 / 2;
    //     printf("Amount of vertices: %d\n", vertAmount);

    //     Graph* graph = create_graph(vertAmount, false);

    //     clock_t start = clock();

    //     load_random_connected_graph(graph);

    //     clock_t end = clock();
    //     double timeSpent = (double)(end-start)/(CLOCKS_PER_SEC);
    //     printf("it took %f seconds to generate the random graph\n", timeSpent);

    //     free_graph(graph);
    // }

    int iterations = 20;
    int vertLength = 5;
    int* vertBenchmarks = malloc(vertLength * sizeof(int));
    int* edgeBenchmarks = malloc(vertLength * sizeof(int));

    for (int i = 0; i < vertLength; i++) {
        vertBenchmarks[i] = pow((i+1)*200, 2);
        //vertBenchmarks[i] = 10000;
        edgeBenchmarks[i] = vertBenchmarks[i]*(i*1.5f + 1.0f);
    }

    graph_generation_benchmark(iterations, vertBenchmarks, edgeBenchmarks, vertLength);

    //targeted_dijkstra_benchmark(iterations, vertBenchmarks, edgeBenchmarks, vertLength);
    //bidirectional_dijkstra_benchmark(iterations, vertBenchmarks, edgeBenchmarks, vertLength);

    //ask_for_normal_dijkstra(graph);
    //ask_for_targeted_dijkstra(graph);
    //ask_for_bidirectional_dijkstra(graph);

    //ask_for_a_star(graph)

    //print_graph(graph);

    //free_graph(graph);

    return 0;
}