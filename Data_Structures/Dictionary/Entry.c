// =============================================================================
// libeom — An open-source C library
// File: Entry.c
// Author: Eric Meehan
// Date: 2/12/21
// =============================================================================

#include <stdlib.h>
#include <string.h>

#include "Entry.h"

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct Entry entry_constructor(void *key, unsigned long key_size, void *value, unsigned long value_size) {
    struct Entry entry;

    entry.key   = key_size > 0 ? malloc(key_size) : NULL;
    entry.value = value_size > 0 ? malloc(value_size) : NULL;

    if (entry.key && key) {
        memcpy(entry.key, key, key_size);
    }

    if (entry.value && value) {
        memcpy(entry.value, value, value_size);
    }

    return entry;
}

void entry_destructor(struct Entry *entry) {
    if (!entry) {
        return;
    }

    free(entry->key);
    free(entry->value);
    free(entry);
}
