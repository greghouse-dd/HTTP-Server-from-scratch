// =============================================================================
// libeom — An open-source C library
// File: LinkedList.h
// Author: Eric Meehan
// Date: 1/31/21
// =============================================================================

/*
 * LinkedList manages a dynamic chain of Nodes using void * payloads, so
 * callers must cast retrieved data back to its original type.
 *
 * Member functions take an explicit struct LinkedList * (similar to `self` in
 * Python), and lifetime is controlled via linked_list_constructor / destructor.
 */

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Node.h"

// -----------------------------------------------------------------------------
// Data Types
// -----------------------------------------------------------------------------

struct LinkedList {
    // Public member variables
    struct Node *head;
    int length;

    // Public member methods
    void (*insert)(struct LinkedList *linked_list, int index, void *data, unsigned long size);
    void (*remove)(struct LinkedList *linked_list, int index);
    void *(*retrieve)(struct LinkedList *linked_list, int index);
    void (*sort)(struct LinkedList *linked_list, int (*compare)(void *a, void *b));
    short (*search)(struct LinkedList *linked_list, void *query, int (*compare)(void *a, void *b));
};

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct LinkedList linked_list_constructor(void);
void linked_list_destructor(struct LinkedList *linked_list);

#endif // LINKED_LIST_H
