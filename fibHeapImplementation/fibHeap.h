#ifndef FIBHEAP_H
#define FIBHEAP_H

#include <stdbool.h>

typedef struct Node {
    int key;
    double value;
    bool isMarked;
    int degree;
    struct Node* parent;
    struct Node* left;
    struct Node* right;
    struct Node* child;
} Node;

typedef struct FibHeap {
    int nodeCount;
    Node* minRoot;
} FibHeap;

extern Node* create_node(int key, double value);

extern FibHeap* create_heap();

extern FibHeap* merge(FibHeap* heap1, FibHeap* heap2);

extern void insert(FibHeap* heap, int key, double value);

extern double peek_min(FibHeap* heap);

extern void delete_min(FibHeap* heap);

extern Node* extract_min(FibHeap* heap);

extern void link_nodes(FibHeap* heap, Node* x, Node* y);

extern void consolidate(FibHeap* heap);

extern void free_heap(FibHeap* heap);

#endif