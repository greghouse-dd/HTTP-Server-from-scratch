// =============================================================================
// libeom — An open-source C library
// File: Dictionary.h
// Author: Eric Meehan
// Date: 2/12/21
// =============================================================================

/*
 * Dictionary stores Entry records inside a BinarySearchTree and tracks
 * inserted keys in a LinkedList for traversal.
 */

#ifndef DICTIONARY_H
#define DICTIONARY_H

#include "../LinkedList.h"
#include "../Trees/BinarySearchTree.h"
#include "Entry.h"

// -----------------------------------------------------------------------------
// Data Types
// -----------------------------------------------------------------------------

struct Dictionary {
    // Member variables
    struct BinarySearchTree binary_search_tree;
    struct LinkedList keys;

    // Public member methods
    void (*insert)(struct Dictionary *dictionary, void *key, unsigned long key_size, void *value, unsigned long value_size);
    void *(*search)(struct Dictionary *dictionary, void *key, unsigned long key_size);
};

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct Dictionary dictionary_constructor(int (*compare)(void *entry_one, void *entry_two));
void dictionary_destructor(struct Dictionary *dictionary);

// -----------------------------------------------------------------------------
// Helper Functions
// -----------------------------------------------------------------------------

int compare_string_keys(void *entry_one, void *entry_two);

#endif // DICTIONARY_H
