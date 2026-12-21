// =============================================================================
// libeom — An open-source C library
// File: LinkedList.c
// Author: Eric Meehan
// Date: 1/31/21
// =============================================================================

#include <stdio.h>
#include <stdlib.h>

#include "LinkedList.h"

// -----------------------------------------------------------------------------
// Static Function Prototypes
// -----------------------------------------------------------------------------

// Private helpers
static struct Node *create_node_ll(void *data, unsigned long size);
static void destroy_node_ll(struct Node *node_to_destroy);

// Public method implementations
static struct Node *iterate_ll(struct LinkedList *linked_list, int index);
static void insert_ll(struct LinkedList *linked_list, int index, void *data, unsigned long size);
static void remove_node_ll(struct LinkedList *linked_list, int index);
static void *retrieve_ll(struct LinkedList *linked_list, int index);
static void bubble_sort_ll(struct LinkedList *linked_list, int (*compare)(void *a, void *b));
static short binary_search_ll(struct LinkedList *linked_list, void *query, int (*compare)(void *a, void *b));

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct LinkedList linked_list_constructor(void) {
    struct LinkedList new_list;

    new_list.head     = NULL;
    new_list.length   = 0;
    new_list.insert   = insert_ll;
    new_list.remove   = remove_node_ll;
    new_list.retrieve = retrieve_ll;
    new_list.sort     = bubble_sort_ll;
    new_list.search   = binary_search_ll;

    return new_list;
}

void linked_list_destructor(struct LinkedList *linked_list) {
    for (int i = 0; i < linked_list->length; i++) {
        linked_list->remove(linked_list, 0);
    }
}

// -----------------------------------------------------------------------------
// Private Methods
// -----------------------------------------------------------------------------

static struct Node *create_node_ll(void *data, unsigned long size) {
    struct Node *new_node = malloc(sizeof(struct Node));
    if (!new_node) {
        return NULL;
    }

    *new_node = node_constructor(data, size);
    return new_node;
}

static void destroy_node_ll(struct Node *node_to_destroy) {
    node_destructor(node_to_destroy);
}

static struct Node *iterate_ll(struct LinkedList *linked_list, int index) {
    if (index < 0 || index >= linked_list->length) {
        return NULL;
    }

    struct Node *cursor = linked_list->head;
    for (int i = 0; i < index; i++) {
        cursor = cursor->next;
    }

    return cursor;
}

// -----------------------------------------------------------------------------
// Public Methods
// -----------------------------------------------------------------------------

static void insert_ll(struct LinkedList *linked_list, int index, void *data, unsigned long size) {
    struct Node *node_to_insert = create_node_ll(data, size);
    if (!node_to_insert) {
        return;
    }

    if (index == 0) {
        node_to_insert->next = linked_list->head;
        linked_list->head = node_to_insert;
    } else {
        struct Node *cursor = iterate_ll(linked_list, index - 1);
        if (!cursor) {
            destroy_node_ll(node_to_insert);
            return;
        }
        node_to_insert->next = cursor->next;
        cursor->next = node_to_insert;
    }

    linked_list->length += 1;
}

static void remove_node_ll(struct LinkedList *linked_list, int index) {
    if (linked_list->length <= 0 || index < 0 || index >= linked_list->length) {
        return;
    }

    if (index == 0) {
        struct Node *node_to_remove = linked_list->head;
        if (node_to_remove) {
            linked_list->head = node_to_remove->next;
            destroy_node_ll(node_to_remove);
        }
    } else {
        struct Node *cursor = iterate_ll(linked_list, index - 1);
        if (!cursor || !cursor->next) {
            return;
        }
        struct Node *node_to_remove = cursor->next;
        cursor->next = node_to_remove->next;
        destroy_node_ll(node_to_remove);
    }

    linked_list->length -= 1;
}

static void *retrieve_ll(struct LinkedList *linked_list, int index) {
    struct Node *cursor = iterate_ll(linked_list, index);
    return cursor ? cursor->data : NULL;
}

static void bubble_sort_ll(struct LinkedList *linked_list, int (*compare)(void *a, void *b)) {
    for (struct Node *i = linked_list->retrieve(linked_list, 0); i; i = i->next) {
        for (struct Node *n = i->next; n; n = n->next) {
            if (compare(i->data, n->data) > 0) {
                void *temporary = n->data;
                n->data = i->data;
                i->data = temporary;
            }
        }
    }
}

static short binary_search_ll(struct LinkedList *linked_list, void *query, int (*compare)(void *a, void *b)) {
    int position = linked_list->length / 2;
    int min_checked = 0;
    int max_checked = linked_list->length;

    while (max_checked > min_checked) {
        void *data = linked_list->retrieve(linked_list, position);
        int cmp = compare(data, query);

        if (cmp > 0) {
            max_checked = position;
            if (position != (min_checked + position) / 2) {
                position = (min_checked + position) / 2;
            } else {
                break;
            }
        } else if (cmp < 0) {
            min_checked = position;
            if (position != (max_checked + position) / 2) {
                position = (max_checked + position) / 2;
            } else {
                break;
            }
        } else {
            return 1;
        }
    }

    return 0;
}
