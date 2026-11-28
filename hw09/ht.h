#ifndef HT_H
#define HT_H

#include <stddef.h>

typedef struct ht ht_t;  /* opaque */

/*
 * Creates a new hash table with nbuckets buckets.
 * Returns NULL if nbuckets is 0 or memory allocation fails.
 */
ht_t *ht_create(size_t nbuckets);

/*
 * Frees all memory used by the hash table.
 * Does nothing if t is NULL.
 */
void ht_destroy(ht_t *t);

/*
 * Adds one occurrence of key to the hash table.
 * Returns 0 on success, -1 if t is NULL or memory allocation fails.
 */
int ht_add(ht_t *t, int key);

/*
 * Returns the number of times key was added.
 * Returns 0 if key was never added or t is NULL.
 */
size_t ht_count(const ht_t *t, int key);

/*
 * Returns the number of distinct keys in the table.
 * Returns 0 if t is NULL.
 */
size_t ht_size(const ht_t *t);

/*
 * Returns the number of nodes in the longest chain.
 * Returns 0 if the table is empty or t is NULL.
 */
size_t ht_longest_chain(const ht_t *t);

#endif
