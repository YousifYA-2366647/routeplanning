#ifndef MINHEAP_H
#define MINHEAP_H

#include <stdbool.h>

////////// Not used anymore //////////
// An element of the min-heap containing a distance and a node
// The distance is the distance from the source to the node
typedef struct Pair {
    double distance;
    int node;
} Pair;

// A heap that has certain properties which allows for certain operations to work faster
// Has a list of pairs (distance and node) to store the distance to each node
// Also stores a max index and cur index which are used for certain operations
typedef struct MinHeap {
    int* keys;
    double* values;
    int* pos;
    int curIndex;
    int maxIndex;
} MinHeap;

// Creates a min-heap that can hold "amountOfValues" amount of values
extern MinHeap* construct_min_heap(int amountOfValues);

// Inserts a new element into the heap
extern void insert_to_min_heap(MinHeap* heap, double distance, int node);

// Re-constructs the heap to keep its heap-structure
extern void heapify(MinHeap* heap, int element);

// Swaps two elements in the heap
extern void swap_elements(MinHeap* heap, int from, int to);

// Returns the key with the smallest value in the heap, usually the first element
extern int pop_min(MinHeap* heap);

extern void decrease_key(MinHeap* heap, int key, double substract);

extern int find_key(MinHeap* heap, int key);

extern double get_value(MinHeap* heap, int key);

// Returns the value of the smallest element in the heap
extern double peek_min(MinHeap* heap);

// Checks whether the heap is empty
extern bool empty_heap(MinHeap* heap);

// Frees the elements in the heap and the heap itself
extern void free_heap(MinHeap* heap);

#endif