// =============================================================================
// libeom — An open-source C library
// File: Node.h
// Author: Eric Meehan
// Date: 1/31/21
// =============================================================================

/*
 * Node is the building block for list structures, storing an arbitrary payload
 * via void * alongside forward and backward links (next / previous).
 *
 * Instances are normally managed by container types (such as LinkedList and
 * Queue). node_constructor copies size bytes into a heap buffer, and
 * node_destructor frees both the payload buffer and the Node itself.
 */

#ifndef NODE_H
#define NODE_H

// -----------------------------------------------------------------------------
// Data Types
// -----------------------------------------------------------------------------

struct Node {
    // Public member variables
    void *data;
    struct Node *next;
    struct Node *previous;
};

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct Node node_constructor(void *data, unsigned long size);
void node_destructor(struct Node *node);

#endif // NODE_H
