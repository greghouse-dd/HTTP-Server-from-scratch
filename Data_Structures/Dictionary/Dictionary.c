// =============================================================================
// libeom — An open-source C library
// File: Dictionary.c
// Author: Eric Meehan
// Date: 2/12/21
// =============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Dictionary.h"

// -----------------------------------------------------------------------------
// Static Function Prototypes
// -----------------------------------------------------------------------------

// Private helpers
static void recursive_dictionary_destroy(struct Node *cursor);

// Public method implementations
static void insert_dict(struct Dictionary *dictionary, void *key, unsigned long key_size, void *value, unsigned long value_size);
static void *search_dict(struct Dictionary *dictionary, void *key, unsigned long key_size);

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct Dictionary dictionary_constructor(int (*compare)(void *key_one, void *key_two)) {
    struct Dictionary dictionary;

    dictionary.binary_search_tree = binary_search_tree_constructor(compare);
    dictionary.keys               = linked_list_constructor();
    dictionary.insert             = insert_dict;
    dictionary.search             = search_dict;

    return dictionary;
}

void dictionary_destructor(struct Dictionary *dictionary) {
    if (!dictionary) {
        return;
    }

    linked_list_destructor(&dictionary->keys);
    recursive_dictionary_destroy(dictionary->binary_search_tree.head);
}

// -----------------------------------------------------------------------------
// Private Methods
// -----------------------------------------------------------------------------

static void recursive_dictionary_destroy(struct Node *cursor) {
    if (!cursor) {
        return;
    }

    if (cursor->previous) {
        recursive_dictionary_destroy(cursor->previous);
    }

    if (cursor->next) {
        recursive_dictionary_destroy(cursor->next);
    }

    entry_destructor((struct Entry *)cursor->data);
    free(cursor);
}

// -----------------------------------------------------------------------------
// Public Methods
// -----------------------------------------------------------------------------

static void insert_dict(struct Dictionary *dictionary, void *key, unsigned long key_size, void *value, unsigned long value_size) {
    struct Entry entry = entry_constructor(key, key_size, value, value_size);

    dictionary->binary_search_tree.insert(&dictionary->binary_search_tree, &entry, sizeof(entry));
    dictionary->keys.insert(&dictionary->keys, dictionary->keys.length, key, key_size);
}

static void *search_dict(struct Dictionary *dictionary, void *key, unsigned long key_size) {
    int dummy_value = 0;
    struct Entry searchable = entry_constructor(key, key_size, &dummy_value, sizeof(dummy_value));

    void *result = dictionary->binary_search_tree.search(&dictionary->binary_search_tree, &searchable);
    free(searchable.key);
    free(searchable.value);

    return result ? ((struct Entry *)result)->value : NULL;
}

// -----------------------------------------------------------------------------
// Helper Functions
// -----------------------------------------------------------------------------

int compare_string_keys(void *entry_one, void *entry_two) {
    const char *key_one = (const char *)((struct Entry *)entry_one)->key;
    const char *key_two = (const char *)((struct Entry *)entry_two)->key;
    int cmp = strcmp(key_one, key_two);

    if (cmp > 0) {
        return 1;
    }
    if (cmp < 0) {
        return -1;
    }
    return 0;
}
