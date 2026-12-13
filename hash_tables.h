#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

#define HASH_TABLE_SIZE 1024

typedef struct HashNode {
    char *key;
    char *value;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode **buckets;
    size_t capacity;
    size_t size;
} HashTable;

// Initialize hash table
int hash_table_init(HashTable *table);

// Insert or update key-value pair
int hash_table_set(HashTable *table,
                   const char *key,
                   const char *value);

// Search for a key
int hash_table_get(HashTable *table,
                   const char *key,
                   char *value_out,
                   size_t out_size);

// Free allocated memory
void hash_table_destroy(HashTable *table);

#endif