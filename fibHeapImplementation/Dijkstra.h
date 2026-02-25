#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "../graphs.h"

// In all three algorithms, negative edge weights are not allowed and will be seen as non-existent

// Bidirectional Dijkstra that returns the shortest distance from a source to a target
// Works by running two unidirectional Dijkstra's simultaneously, one from the source, one from the target
// Program terminates when the two Dijkstra's meet (or when the entire graph has been traversed if no path was found)
double bidirectional_dijkstra(Graph* graph, int source, int target, int* visits);

// Unidirectional Dijkstra that returns the distance from a source to every other node
double* dijkstra(Graph* graph, int source);

// Unidirectional Dijkstra with a target, terminates early when the target node is flagged as visited
double targeted_dijkstra(Graph* graph, int source, int target, int* visits);

#endif