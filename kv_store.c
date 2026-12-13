#define _POSIX_C_SOURCE 200809L

#include "kv_store.h"
#include <stdio.h>
#include <string.h>

// Initialize store and lock
int kv_store_init(KVStore *store) {

    if (store == NULL)
        return 0;

    memset(store, 0, sizeof(KVStore));

    if (!hash_table_init(&store->table))
        return 0;

    if (pthread_rwlock_init(&store->lock, NULL) != 0) {
        hash_table_destroy(&store->table);
        return 0;
    }

    store->initialized = 1;

    return 1;
}

// Insert data with write lock
int kv_store_set(KVStore *store,
                 const char *key,
                 const char *value) {

    if (!store || !store->initialized)
        return 0;

    pthread_rwlock_wrlock(&store->lock);

    int result = hash_table_set(
        &store->table,
        key,
        value
    );

    pthread_rwlock_unlock(&store->lock);

    return result;
}

// Read data with read lock
int kv_store_get(KVStore *store,
                 const char *key,
                 char *value_out,
                 size_t out_size) {

    if (!store || !store->initialized)
        return 0;

    pthread_rwlock_rdlock(&store->lock);

    int result = hash_table_get(
        &store->table,
        key,
        value_out,
        out_size
    );

    pthread_rwlock_unlock(&store->lock);

    return result;
}

// Destroy store
void kv_store_destroy(KVStore *store) {

    if (!store || !store->initialized)
        return;

    pthread_rwlock_wrlock(&store->lock);

    hash_table_destroy(&store->table);

    pthread_rwlock_unlock(&store->lock);

    pthread_rwlock_destroy(&store->lock);

    store->initialized = 0;
}