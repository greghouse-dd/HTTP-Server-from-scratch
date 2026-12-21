// =============================================================================
// libeom — An open-source C library
// File: Queue.h
// Author: Eric Meehan
// Date: 2/3/21
// =============================================================================

/*
 * Queue wraps LinkedList to enforce FIFO (First-In, First-Out) ordering:
 * items are always appended at the back and inspected or removed from the front.
 */

#ifndef QUEUE_H
#define QUEUE_H

#include "LinkedList.h"

// -----------------------------------------------------------------------------
// Data Types
// -----------------------------------------------------------------------------

struct Queue {
    // Member variables
    struct LinkedList list;

    // Public member methods
    void (*push)(struct Queue *queue, void *data, unsigned long size);
    void *(*peek)(struct Queue *queue);
    void (*pop)(struct Queue *queue);
};

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct Queue queue_constructor(void);
void queue_destructor(struct Queue *queue);

#endif // QUEUE_H
