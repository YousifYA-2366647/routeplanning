#ifndef FIBHEAP_C
#define FIBHEAP_C

#include "fibHeap.h"
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

Node* create_node(int key, double value) {
    Node* newNode = malloc(sizeof(Node));
    newNode->key = key;
    newNode->value = value;
    newNode->parent = NULL;
    newNode->left = newNode;
    newNode->right = newNode;
    newNode->child = NULL;
    newNode->degree = 0;
    newNode->isMarked = false;

    return newNode;
}

FibHeap* create_heap() {
    FibHeap* heap = malloc(sizeof(FibHeap));
    heap->nodeCount = 0;
    heap->minRoot = NULL;

    return heap;
}

FibHeap* merge(FibHeap* heap1, FibHeap* heap2) {
    FibHeap* newHeap = create_heap();

    if (heap1->minRoot == NULL) return heap2;
    if (heap2->minRoot == NULL) return heap1;

    // Concatenate the two root lists by linking them
    Node* heap1_right = heap1->minRoot->right;
    Node* heap2_left = heap2->minRoot->left;

    heap1->minRoot->right = heap2->minRoot;
    heap2->minRoot->left = heap1->minRoot;
    heap1_right->left = heap2_left;
    heap2_left->right = heap1_right;

    // Update the new minimum root
    newHeap->minRoot = (heap1->minRoot->value < heap2->minRoot->value) ? heap1->minRoot: heap2->minRoot;

    newHeap->nodeCount = heap1->nodeCount + heap2->nodeCount;

    // Free the heaps
    heap1->minRoot = NULL;
    heap1->nodeCount = 0;
    heap2->minRoot = NULL;
    heap2->nodeCount = 0;

    return newHeap;
}

void insert(FibHeap* heap, int key, double value) {
    Node* newNode = create_node(key, value);

    if (heap->minRoot == NULL) {
        heap->minRoot = newNode;
    }
    else {
        // Insert the new node into the root list
        Node* rootRight = heap->minRoot->right;
        heap->minRoot->right = newNode;
        newNode->left = heap->minRoot;
        newNode->right = rootRight;
        rootRight->left = newNode;

        // Update the minimum root if needed
        if (newNode->value < heap->minRoot->value) {
            heap->minRoot = newNode;
        }
    }
}

double peek_min(FibHeap* heap) {
    if (heap->minRoot == NULL) {
        return INFINITY;
    }
    return heap->minRoot->value;
}

void delete_min(FibHeap* heap);

Node* extract_min(FibHeap* heap) {
    if (heap->minRoot == NULL) {
        return NULL;
    }

    Node* minimum = heap->minRoot;
    Node* child = minimum->child;

    if (child != NULL) {
        Node* curChild = child->right;
        while (child != curChild) {
            // sever link with parent
            child->parent = NULL;

            // place the children in place of the root
            Node* rightNode = heap->minRoot->right;
            heap->minRoot->right = child;
            child->left = heap->minRoot;
            child->right = rightNode;
            rightNode->left = child;

            // Go to next child
            child = curChild->right;
        }
    }

    minimum->left->right = minimum->right;
    minimum->right->left = minimum->left;

    if (minimum == minimum->right) {
        heap->minRoot = NULL;
    }
    else {
        heap->minRoot = minimum->right;
        consolidate(heap);
    }

    heap->nodeCount--;
    return minimum;
}

void link_nodes(FibHeap* heap, Node* x, Node* y) {
    y->left->right = y->right;
    y->right->left = y->left;

    y->parent = x;
    if (x->child == NULL) {
        x->child = y;
        y->left = y;
        y->right = y;
    }
    else {
        Node* child = x->child;
        y->left = child;
        y->right = child->right;
        child->right->left = y;
        child->right = y;
    }
    x->degree++;
    y->isMarked = false;
}

void consolidate(FibHeap* heap) {
    Node* degrees[64];
    for (int i = 0; i < 64; i++) {
        degrees[i] = NULL;
    }

    Node* start = heap->minRoot;
    if (start == NULL) {
        return;
    }

    Node* curNode = start->right;
    while (curNode != start) {
        Node* x = curNode;
        int degree = x->degree;
        curNode = curNode->right;

        while (degrees[degree] != NULL) {
            Node* y = degrees[degree];
            if (x->value > y->value) {
                Node* temp = x;
                x = y;
                y = temp;
            }
            link_nodes(heap, x, y);
        }
    }
}

#endif