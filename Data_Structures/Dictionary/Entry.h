// =============================================================================
// libeom — An open-source C library
// File: Entry.h
// Author: Eric Meehan
// Date: 2/12/21
// =============================================================================

/*
 * Entry represents a single key/value pair stored inside a Dictionary.
 * Both key and value are owned as heap-allocated byte copies via void *.
 */

#ifndef ENTRY_H
#define ENTRY_H

// -----------------------------------------------------------------------------
// Data Types
// -----------------------------------------------------------------------------

struct Entry {
    void *key;
    void *value;
};

// -----------------------------------------------------------------------------
// Constructors & Destructors
// -----------------------------------------------------------------------------

struct Entry entry_constructor(void *key, unsigned long key_size, void *value, unsigned long value_size);
void entry_destructor(struct Entry *entry);

#endif // ENTRY_H
