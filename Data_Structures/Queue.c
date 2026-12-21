// =============================================================================
// libeom — An open-source C library
// File: Queue.c
// Author: Eric Meehan
// Date: 2/3/21
// =============================================================================

#include "Queue.h"

// -----------------------------------------------------------------------------
// Static Function Prototypes
// -----------------------------------------------------------------------------

static void push(struct Queue *queue, void *data, unsigned long size);
static void *peek(struct Queue *queue);
static void pop(struct Queue *queue);

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct Queue queue_constructor(void) {
    struct Queue queue;

    queue.list = linked_list_constructor();
    queue.push = push;
    queue.peek = peek;
    queue.pop  = pop;

    return queue;
}

void queue_destructor(struct Queue *queue) {
    linked_list_destructor(&queue->list);
}

// -----------------------------------------------------------------------------
// Public Methods
// -----------------------------------------------------------------------------

// Appends an item to the back of the queue.
static void push(struct Queue *queue, void *data, unsigned long size) {
    queue->list.insert(&queue->list, queue->list.length, data, size);
}

// Returns the data at the front of the queue without removing it.
static void *peek(struct Queue *queue) {
    return queue->list.retrieve(&queue->list, 0);
}

// Removes the item at the front of the queue.
static void pop(struct Queue *queue) {
    queue->list.remove(&queue->list, 0);
}
