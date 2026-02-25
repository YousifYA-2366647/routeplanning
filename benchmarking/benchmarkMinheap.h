#ifndef BENCHMARKMINHEAP_H
#define BENCHMARKMINHEAP_H

#include "../graphs.h"

extern void targeted_dijkstra_benchmark(int iterations, int* vertBenchmarks, int* edgeBenchmarks, int benchLength);

extern void bidirectional_dijkstra_benchmark(int iterations, int* vertBenchmarks, int* edgeBenchmarks, int benchLength);

#endif