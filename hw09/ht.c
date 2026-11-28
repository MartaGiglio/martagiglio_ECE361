#include <stdio.h>
#include <stdlib.h>

#include "ht.h"

/* Node of a linked list */
typedef struct node {
    int key;
    size_t count;
    struct node *next;
} node_t;

/* Internal structure of the hash table */
struct ht {
    size_t nbuckets;
    size_t size;
    node_t **buckets;
};

/* Creates a new hash table */
ht_t *ht_create(size_t nbuckets)
{
    if (nbuckets == 0) {
        return NULL;
    }

    ht_t *t = malloc(sizeof(ht_t));

    if (t == NULL) {
        return NULL;
    }

    t->buckets = calloc(nbuckets, sizeof(node_t *));

    if (t->buckets == NULL) {
        free(t);
        return NULL;
    }

    t->nbuckets = nbuckets;
    t->size = 0;

    return t;
}

/* Frees the entire hash table */
void ht_destroy(ht_t *t)
{
    if (t == NULL) {
        return;
    }

    for (size_t i = 0; i < t->nbuckets; i++) {
        node_t *current = t->buckets[i];

        while (current != NULL) {
            node_t *next = current->next;
            free(current);
            current = next;
        }
    }

    free(t->buckets);
    free(t);
}

/* Adds a key or increments its count */
int ht_add(ht_t *t, int key)
{
    if (t == NULL) {
        return -1;
    }

    size_t index = (size_t)key % t->nbuckets;

    node_t *current = t->buckets[index];

    while (current != NULL) {
        if (current->key == key) {
            current->count++;
            return 0;
        }

        current = current->next;
    }

    node_t *new_node = malloc(sizeof(node_t));

    if (new_node == NULL) {
        return -1;
    }

    new_node->key = key;
    new_node->count = 1;
    new_node->next = t->buckets[index];

    t->buckets[index] = new_node;
    t->size++;

    return 0;
}

/* Returns the count of a key */
size_t ht_count(const ht_t *t, int key)
{
    if (t == NULL) {
        return 0;
    }

    size_t index = (size_t)key % t->nbuckets;

    node_t *current = t->buckets[index];

    while (current != NULL) {
        if (current->key == key) {
            return current->count;
        }

        current = current->next;
    }

    return 0;
}

/* Returns the number of distinct keys */
size_t ht_size(const ht_t *t)
{
    if (t == NULL) {
        return 0;
    }

    return t->size;
}

/* Returns the longest chain */
size_t ht_longest_chain(const ht_t *t)
{
    if (t == NULL) {
        return 0;
    }

    size_t longest = 0;

    for (size_t i = 0; i < t->nbuckets; i++) {
        size_t length = 0;

        node_t *current = t->buckets[i];

        while (current != NULL) {
            length++;
            current = current->next;
        }

        if (length > longest) {
            longest = length;
        }
    }

    return longest;
}
