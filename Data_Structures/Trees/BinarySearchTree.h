// =============================================================================
// libeom — An open-source C library
// File: BinarySearchTree.h
// Author: Eric Meehan
// Date: 2/11/21
// =============================================================================

/*
 * BinarySearchTree stores generic payloads inside Node records with up to two
 * children: smaller values go left (previous) and larger values go right (next).
 *
 * Callers supply a comparison callback returning >0, <0, or 0 for data values.
 */

#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include "../Node.h"

// -----------------------------------------------------------------------------
// Data Types
// -----------------------------------------------------------------------------

struct BinarySearchTree {
    // Public member variables
    struct Node *head;

    // Public member methods
    int (*compare)(void *data_one, void *data_two);
    void *(*search)(struct BinarySearchTree *tree, void *data);
    void (*insert)(struct BinarySearchTree *tree, void *data, unsigned long size);
};

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct BinarySearchTree binary_search_tree_constructor(int (*compare)(void *data_one, void *data_two));
void binary_search_tree_destructor(struct BinarySearchTree tree);

// -----------------------------------------------------------------------------
// Helper Functions
// -----------------------------------------------------------------------------

int binary_search_tree_int_compare(void *data_one, void *data_two);
int binary_search_tree_float_compare(void *data_one, void *data_two);
int binary_search_tree_char_compare(void *data_one, void *data_two);
int binary_search_tree_str_compare(void *data_one, void *data_two);

#endif // BINARY_SEARCH_TREE_H
