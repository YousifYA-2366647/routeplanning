#ifndef BENCHMARKFIBHEAP_H
#define BENCHMARKFIBHEAP_H

#include "../graphs.h"

extern void targeted_dijkstra_fib_benchmark(int iterations, int* vertBenchmarks, int* edgeBenchmarks, int benchLength);

extern void bidirectional_dijkstra_fib_benchmark(int iterations, int* vertBenchmarks, int* edgeBenchmarks, int benchLength);

#endif