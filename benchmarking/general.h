#ifndef GENERAL_H
#define GENERAL_H

#include "../graphs.h"

typedef struct Stats {
    double mu;
    double var;
    double std;
} Stats;

extern void print_graph(Graph* graph);

extern void graph_generation_benchmark(int iterations, int* vertBenchmarks, int* edgeBenchmarks, int benchLength);

#endif