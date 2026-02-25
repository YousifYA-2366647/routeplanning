#ifndef FIBHEAP_C
#define FIBHEAP_C
#define PHI 1.61803398875

#include "fibHeap.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// ========================================================================================= //
//                                      HELPERS                                              //
// ========================================================================================= //

void print_node_list(Node* start, int depth) {
    if (!start) return;

    Node* cur = start;
    do {
        for (int i = 0; i < depth; i++) {
            printf("    ");
        }

        printf("%d\n", cur->key);

        if (cur->child) {
            print_node_list(cur->child, depth + 1);
        }

        cur = cur->right;
    } while (cur != start);
}

void print_heap(FibHeap* heap) {
    if (!heap || !heap->minRoot) return;
    print_node_list(heap->minRoot, 0);
}

static int max_degree(int n) {
    if (n <= 1) return 0;
    return (int)ceil(log((double)n) / log(PHI)) + 1;
}

static void remove_from_list(Node* node) {
    if (!node) return;
    node->left->right = node->right;
    node->right->left = node->left;
    node->left = node;
    node->right = node;
}

static void add_to_list(Node* list, Node* node) {
    if (!node || !list) return;
    node->right = list;
    node->left = list->left;
    list->left->right = node;
    list->left = node;
}

static void link_nodes(FibHeap* heap, Node* parent, Node* child) {
    remove_from_list(child);
    if (!parent->child) {
        parent->child = child;
        child->left = child;
        child->right = child;
    }
    else {
        add_to_list(parent->child, child);
    }

    child->parent = parent;
    parent->degree++;
    child->isMarked = false;
}

static void cut(FibHeap* heap, Node* parent, Node* child) {
    if (parent->child == child) {
        if (child->right == child) {
            parent->child = NULL;
        }
        else {
            parent->child = child->right;
        }
    }
    remove_from_list(child);
    parent->degree--;

    add_to_list(heap->minRoot, child);
    child->parent = NULL;
    child->isMarked = false;
}

static void cascading_cut(FibHeap* heap, Node* node) {
    Node* parent = node->parent;
    if (parent) {
        if (!node->isMarked) {
            node->isMarked = true;
        }
        else {
            cut(heap, parent, node);
            cascading_cut(heap, parent);
        }
    }
}

// ========================================================================================= //
//                                   Core Operations                                         //
// ========================================================================================= //

Node* create_fib_node(int key, double value) {
    Node* newNode = malloc(sizeof(struct Node));

    if (!newNode) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    newNode->child = NULL;
    newNode->parent = NULL;
    newNode->right = newNode;
    newNode->left = newNode;
    newNode->degree = 0;
    newNode->isMarked = false;
    newNode->key = key;
    newNode->value = value;

    return newNode;
}

FibHeap* create_heap() {
    FibHeap* newHeap = malloc(sizeof(struct FibHeap));

    if (!newHeap) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    newHeap->minRoot = NULL;
    newHeap->nodeCount = 0;

    return newHeap;
}

FibHeap* merge(FibHeap* heap1, FibHeap* heap2) {
    if (!heap1 && !heap2) return NULL;
    if (!heap1 || !heap1->minRoot) return heap2;
    if (!heap2 || !heap2->minRoot) return heap1;

    FibHeap* newHeap = create_heap();
    newHeap->minRoot = heap1->minRoot;
    newHeap->nodeCount = heap1->nodeCount + heap2->nodeCount;

    Node* heap1Last = heap1->minRoot->left;
    Node* heap2Last = heap2->minRoot->left;

    heap1Last->right = heap2->minRoot;
    heap2->minRoot->left = heap1Last;
    heap2Last->right = heap1->minRoot;
    heap1->minRoot->left = heap2Last;

    if (heap2->minRoot-> value < newHeap->minRoot->value) {
        newHeap->minRoot = heap2->minRoot;
    }

    return newHeap;
}

Node* insert(FibHeap* heap, int key, double value) {
    if (!heap) return NULL;

    Node* newNode = create_fib_node(key, value);

    if (!heap->minRoot) {
        heap->minRoot = newNode;
    }
    else {
        add_to_list(heap->minRoot, newNode);
        if (newNode->value < heap->minRoot->value) {
            heap->minRoot = newNode;
        }
    }
    heap->nodeCount++;
    return newNode;
}

double peek_min(FibHeap* heap) {
    if (!heap || !heap->minRoot) {
        return INFINITY;
    }
    return heap->minRoot->value;
}

Node* extract_min(FibHeap* heap) {
    if (!heap || !heap->minRoot) {
        return NULL;
    }

    Node* minimum = heap->minRoot;
    if (minimum->child) {
        Node* child = minimum->child;
        Node* firstChild = child;
        
        do {
            Node* nextChild = child->right;
            child->parent = NULL;

            if (minimum->right == minimum) {
                heap->minRoot = child;
            }
            else {
                add_to_list(heap->minRoot, child);
            }
            child = nextChild;
        } while (child != firstChild);

        heap->minRoot = firstChild;
    }
    else {
        if (minimum->right == minimum) {
            heap->minRoot = NULL;
        }
        else {
            heap->minRoot = minimum->right;
        }
    }

    remove_from_list(minimum);
    if (heap->minRoot)
        consolidate(heap);
    heap->nodeCount--;

    minimum->left = minimum;
    minimum->right = minimum;
    minimum->child = NULL;
    minimum->parent = NULL;

    return minimum;
}

void consolidate(FibHeap* heap) {
    if (!heap || !heap->minRoot) return;

    int maxDeg = max_degree(heap->nodeCount);
    Node** degrees = calloc(maxDeg, sizeof(Node*));
    if (!degrees) {
        perror("Malloc failed in consolidate");
        exit(EXIT_FAILURE);
    }

    int rootCount = 0;
    Node* current = heap->minRoot;
    do {
        rootCount++;
        current = current->right;
    } while(current != heap->minRoot);

    Node** roots = malloc(rootCount*sizeof(Node*));
    if (!roots) {
        perror("Malloc failed in consolidate");
        free(degrees);
        exit(EXIT_FAILURE);
    }

    current = heap->minRoot;
    for (int i = 0; i < rootCount; i++) {
        roots[i] = current;
        current = current->right;
    }

    for (int i = 0; i < rootCount; i++) {
        Node* node = roots[i];
        int degree = node->degree;
        while (degrees[degree]) {

            Node* other = degrees[degree];

            if (node->value > other->value) {
                Node* temp = node;
                node = other;
                other = temp;
            }

            link_nodes(heap, node, other);
            heap->minRoot = node;
            degrees[degree] = NULL;
            degree++;
        }
        degrees[degree] = node;
    }

    heap->minRoot = NULL;
    for (int i = 0; i < maxDeg; i++) {
        if (degrees[i]) {
            if (!heap->minRoot) {
                heap->minRoot = degrees[i];
                heap->minRoot->left = heap->minRoot;
                heap->minRoot->right = heap->minRoot;
            }
            else {
                add_to_list(heap->minRoot, degrees[i]);
                if (degrees[i]->value < heap->minRoot->value) {
                    heap->minRoot = degrees[i];
                }
            }
        }
    }

    free(degrees);
    free(roots);
}

void decrease_key(FibHeap* heap, Node* node, double newValue) {
    if (!heap || !node || newValue > node->value) return;

    node->value = newValue;
    Node* parent = node->parent;

    if (parent && node->value < parent->value) {
        cut(heap, parent, node);
        cascading_cut(heap, parent);
    }

    if (node->value < heap->minRoot->value) {
        heap->minRoot = node;
    }
}

void delete_node(FibHeap* heap, Node* node) {
    if (!heap || !node) return;

    decrease_key(heap, node, -INFINITY);
    Node* extracted = extract_min(heap);
    if (extracted) {
        free(extracted);
    }
}

bool empty_heap(FibHeap* heap) {
    return (!heap || !heap->minRoot);
}

static void free_node_recursively(Node* node) {
    if (!node) return;

    if (node->child) {
        Node* child = node->child;
        Node* firstChild = child;
        do {
            Node* nextChild = child->right;
            free_node_recursively(child);
            child = nextChild;
        } while (child != firstChild);
    }
    free(node);
}

void free_heap(FibHeap* heap) {
    if (!heap) return;

    if (heap->minRoot) {
        Node* root = heap->minRoot;
        Node* firstRoot = root;
        do {
            Node* nextRoot = root->right;
            free_node_recursively(root);
            root = nextRoot;
        } while (root != firstRoot);
    }

    free(heap);
}

#endif