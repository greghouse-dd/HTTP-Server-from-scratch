// =============================================================================
// libeom — An open-source C library
// File: Node.c
// Author: Eric Meehan
// Date: 2/4/21
// =============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Node.h"

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct Node node_constructor(void *data, unsigned long size) {
    if (size < 1) {
        fprintf(stderr, "Invalid data size for node.\n");
        exit(EXIT_FAILURE);
    }

    struct Node node;
    node.data = malloc(size);
    if (!node.data) {
        fprintf(stderr, "Failed to allocate memory for node data.\n");
        exit(EXIT_FAILURE);
    }

    if (data) {
        memcpy(node.data, data, size);
    }

    node.next     = NULL;
    node.previous = NULL;

    return node;
}

void node_destructor(struct Node *node) {
    if (!node) {
        return;
    }

    free(node->data);
    free(node);
}
