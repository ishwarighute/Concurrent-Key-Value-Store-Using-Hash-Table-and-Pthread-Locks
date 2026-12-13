#ifndef KV_STORE_H
#define KV_STORE_H

#include "hash_table.h"
#include <pthread.h>
#include <stddef.h>

typedef struct {
    HashTable table;
    pthread_rwlock_t lock;
    int initialized;
} KVStore;

// Initialize key-value store
int kv_store_init(KVStore *store);

// Insert or update a key-value pair
int kv_store_set(KVStore *store,
                 const char *key,
                 const char *value);

// Read a value using its key
int kv_store_get(KVStore *store,
                 const char *key,
                 char *value_out,
                 size_t out_size);

// Destroy key-value store
void kv_store_destroy(KVStore *store);

#endif