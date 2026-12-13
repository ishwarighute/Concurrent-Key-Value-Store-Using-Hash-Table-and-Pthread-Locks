#include "hash_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Hash function
static unsigned long hash_function(const char *key) {
    unsigned long hash = 2166136261u;

    while (*key) {
        hash ^= (unsigned char)*key++;
        hash *= 16777619u;
    }

    return hash;
}

// Initialize hash table
int hash_table_init(HashTable *table) {
    if (table == NULL)
        return 0;

    table->capacity = HASH_TABLE_SIZE;
    table->size = 0;

    table->buckets = calloc(
        table->capacity,
        sizeof(HashNode *)
    );

    return table->buckets != NULL;
}

// Insert or update data
int hash_table_set(HashTable *table,
                   const char *key,
                   const char *value) {

    if (!table || !table->buckets || !key || !value)
        return 0;

    unsigned long index =
        hash_function(key) % table->capacity;

    HashNode *current = table->buckets[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            char *new_value = malloc(strlen(value) + 1);

            if (!new_value)
                return 0;

            strcpy(new_value, value);

            free(current->value);
            current->value = new_value;

            return 1;
        }

        current = current->next;
    }

    HashNode *new_node = malloc(sizeof(HashNode));

    if (!new_node)
        return 0;

    new_node->key = malloc(strlen(key) + 1);
    new_node->value = malloc(strlen(value) + 1);

    if (!new_node->key || !new_node->value) {
        free(new_node->key);
        free(new_node->value);
        free(new_node);
        return 0;
    }

    strcpy(new_node->key, key);
    strcpy(new_node->value, value);

    new_node->next = table->buckets[index];
    table->buckets[index] = new_node;

    table->size++;

    return 1;
}

// Search data
int hash_table_get(HashTable *table,
                   const char *key,
                   char *value_out,
                   size_t out_size) {

    if (!table || !table->buckets ||
        !key || !value_out || out_size == 0)
        return 0;

    unsigned long index =
        hash_function(key) % table->capacity;

    HashNode *current = table->buckets[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {

            size_t length = strlen(current->value);

            if (length >= out_size)
                return 0;

            strcpy(value_out, current->value);

            return 1;
        }

        current = current->next;
    }

    return 0;
}

// Free memory
void hash_table_destroy(HashTable *table) {

    if (!table || !table->buckets)
        return;

    for (size_t i = 0; i < table->capacity; i++) {

        HashNode *current = table->buckets[i];

        while (current != NULL) {
            HashNode *temp = current;

            current = current->next;

            free(temp->key);
            free(temp->value);
            free(temp);
        }
    }

    free(table->buckets);

    table->buckets = NULL;
    table->size = 0;
    table->capacity = 0;
}