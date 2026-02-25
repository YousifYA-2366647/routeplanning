#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#include "benchmarking/benchmarkFibheap.h"
#include "testing/testingFibheap.h"

int main(int argc, char* argv[]) {
    //Graph* graph = create_graph(AMOUNT_OF_VERTICES, false);

    //load_generated_graph(graph);
    //load_known_graph(graph);
    //load_grid_graph(graph);
    //load_random_connected_graph(graph);

    int iterations = 50;
    int vertLength = 5;
    int* vertBenchmarks = malloc(vertLength * sizeof(int));
    int* edgeBenchmarks = malloc(vertLength * sizeof(int));

    for (int i = 0; i < vertLength; i++) {
        vertBenchmarks[i] = pow((i+1)*200, 2);
        edgeBenchmarks[i] = vertBenchmarks[i]*(i*1.5f + 1.0f);
    }

    //graph_generation_benchmark(iterations, vertBenchmarks, edgeBenchmarks, vertLength);
    //targeted_dijkstra_fib_benchmark(iterations, vertBenchmarks, edgeBenchmarks, vertLength);
    bidirectional_dijkstra_fib_benchmark(iterations, vertBenchmarks, edgeBenchmarks, vertLength);

    free(vertBenchmarks);
    free(edgeBenchmarks);

    //ask_for_normal_dijkstra(graph);
    //ask_for_targeted_dijkstra(graph);
    //ask_for_bidirectional_dijkstra(graph);

    //ask_for_a_star(graph);

    //free_graph(graph);

    return 0;
}