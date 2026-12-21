// =============================================================================
// libeom — An open-source C library
// File: BinarySearchTree.c
// Author: Eric Meehan
// Date: 2/11/21
// =============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BinarySearchTree.h"

// -----------------------------------------------------------------------------
// Static Function Prototypes
// -----------------------------------------------------------------------------

// Private helpers
static struct Node *create_node_bst(void *data, unsigned long size);
static void destroy_node_bst(struct Node *node_to_destroy);
static struct Node *iterate_bst(struct BinarySearchTree *tree, struct Node *cursor, void *data, int *direction);
static void recursive_tree_destruction(struct Node *node);

// Public method implementations
static void *search_bst(struct BinarySearchTree *tree, void *data);
static void insert_bst(struct BinarySearchTree *tree, void *data, unsigned long size);

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct BinarySearchTree binary_search_tree_constructor(int (*compare)(void *data_one, void *data_two)) {
    struct BinarySearchTree tree;

    tree.head    = NULL;
    tree.compare = compare;
    tree.search  = search_bst;
    tree.insert  = insert_bst;

    return tree;
}

void binary_search_tree_destructor(struct BinarySearchTree tree) {
    recursive_tree_destruction(tree.head);
}

// -----------------------------------------------------------------------------
// Private Methods
// -----------------------------------------------------------------------------

static struct Node *create_node_bst(void *data, unsigned long size) {
    struct Node *new_node = malloc(sizeof(struct Node));
    if (!new_node) {
        return NULL;
    }

    *new_node = node_constructor(data, size);
    return new_node;
}

static void destroy_node_bst(struct Node *node_to_destroy) {
    node_destructor(node_to_destroy);
}

static struct Node *iterate_bst(struct BinarySearchTree *tree, struct Node *cursor, void *data, int *direction) {
    if (!tree || !cursor || !tree->compare || !direction) {
        return NULL;
    }

    int cmp = tree->compare(cursor->data, data);

    if (cmp > 0) {
        if (cursor->next) {
            return iterate_bst(tree, cursor->next, data, direction);
        }
        *direction = 1;
        return cursor;
    }

    if (cmp < 0) {
        if (cursor->previous) {
            return iterate_bst(tree, cursor->previous, data, direction);
        }
        *direction = -1;
        return cursor;
    }

    *direction = 0;
    return cursor;
}

static void recursive_tree_destruction(struct Node *node) {
    if (!node) {
        return;
    }

    if (node->previous) {
        recursive_tree_destruction(node->previous);
    }

    if (node->next) {
        recursive_tree_destruction(node->next);
    }

    destroy_node_bst(node);
}

// -----------------------------------------------------------------------------
// Public Methods
// -----------------------------------------------------------------------------

static void *search_bst(struct BinarySearchTree *tree, void *data) {
    if (!tree || !tree->head) {
        return NULL;
    }

    int direction = 0;
    struct Node *cursor = iterate_bst(tree, tree->head, data, &direction);
    return (cursor && direction == 0) ? cursor->data : NULL;
}

static void insert_bst(struct BinarySearchTree *tree, void *data, unsigned long size) {
    if (!tree) {
        return;
    }

    if (!tree->head) {
        tree->head = create_node_bst(data, size);
        return;
    }

    int direction = 0;
    struct Node *cursor = iterate_bst(tree, tree->head, data, &direction);
    if (!cursor) {
        return;
    }

    if (direction > 0) {
        cursor->next = create_node_bst(data, size);
    } else if (direction < 0) {
        cursor->previous = create_node_bst(data, size);
    }
}

// -----------------------------------------------------------------------------
// Helper Functions
// -----------------------------------------------------------------------------

int binary_search_tree_str_compare(void *data_one, void *data_two) {
    int comparison = strcmp((const char *)data_one, (const char *)data_two);

    if (comparison > 0) {
        return 1;
    }
    if (comparison < 0) {
        return -1;
    }
    return 0;
}
