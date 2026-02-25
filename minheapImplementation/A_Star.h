#ifndef A_STAR_H
#define A_STAR_H

#include "../graphs.h"

double heuristic(int node, int target);

extern double a_star(Graph* graph, int source, int target, int* visits);

extern double bidirectional_a_star(Graph* graph, int source, int target);

#endif