#ifndef MINHEAP_C
#define MINHEAP_C

#include "minheap.h"
#include <stdlib.h>
#include <math.h>

MinHeap* construct_min_heap(int amountOfValues) {
    MinHeap* heap = malloc(sizeof(MinHeap));

    heap->keys = malloc(amountOfValues*sizeof(int));
    heap->values = malloc(amountOfValues*sizeof(double));
    heap->pos = malloc((amountOfValues+1)*sizeof(int));
    for (int i = 0; i <= amountOfValues; i++) {
        heap->pos[i] = -1;
    }

    heap->curIndex = 0;
    heap->maxIndex = amountOfValues-1;

    return heap;
}

void swap_elements(MinHeap* heap, int from, int to) {
    heap->pos[heap->keys[from]] = to;
    heap->pos[heap->keys[to]] = from;

    int keyTemp = heap->keys[from];
    heap->keys[from] = heap->keys[to];
    heap->keys[to] = keyTemp;

    double valueTemp = heap->values[from];
    heap->values[from] = heap->values[to];
    heap->values[to] = valueTemp;
}

void insert_to_min_heap(MinHeap* heap, double distance, int node) {
    if (heap->curIndex > heap->maxIndex) {
        return;
    }

    heap->keys[heap->curIndex] = node;
    heap->values[heap->curIndex] = distance;

    heap->pos[node] = heap->curIndex;

    heap->curIndex++;

    int index = heap->curIndex - 1;
    while (index > 0 && heap->values[(index-1) / 2] > heap->values[index]) {
        swap_elements(heap, (index-1)/2, index);

        index = (index-1)/2;
    }
}

void heapify(MinHeap* heap, int element) {
    int smallest = element;
    int left = 2*element + 1;
    int right = 2*element + 2;

    if (left < heap->curIndex && heap->values[left] < heap->values[smallest]) {
        smallest = left;
    }

    if (right < heap->curIndex && heap->values[right] < heap->values[smallest]) {
        smallest = right;
    }

    if (smallest != element) {
        swap_elements(heap, element, smallest);
        heapify(heap, smallest);
    }
}

int pop_min(MinHeap* heap) {
    if (heap->curIndex == 0) {
        return -1;
    }
    int node = heap->keys[0];
    heap->keys[0] = heap->keys[heap->curIndex-1];
    heap->values[0] = heap->values[heap->curIndex-1];
    heap->pos[node] = -1;
    heap->pos[heap->keys[heap->curIndex-1]] = 0;
    heap->curIndex--;

    heapify(heap, 0);
    return node;
}

double peek_min(MinHeap* heap) {
    if (heap == NULL || heap->curIndex == 0) {
        return NAN;
    }
    return heap->values[0];
}

int find_key(MinHeap* heap, int key) {
    return heap->pos[key];
}

double get_value(MinHeap* heap, int key) {
    int index = find_key(heap, key);
    if (index == -1) {
        return NAN;
    }
    return heap->values[index];
}

void decrease_key(MinHeap* heap, int key, double substract) {
    int index = find_key(heap, key);
    if (index == -1) {
        return;
    }

    heap->values[index] -= substract;
    
    int parentIndex = (index-1)/2;
    while (index > 0 && heap->values[index] < heap->values[parentIndex]) {
        swap_elements(heap, index, parentIndex);
        index = parentIndex;
        parentIndex = (index-1)/2;
    }
}

bool empty_heap(MinHeap* heap) {
    return heap->curIndex == 0;
}

void free_heap(MinHeap* heap) {
    if (!heap) {
        return;
    }
    free(heap->keys);
    free(heap->values);
    free(heap->pos);
    free(heap);
}

#endif