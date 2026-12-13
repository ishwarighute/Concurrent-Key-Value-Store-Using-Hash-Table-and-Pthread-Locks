#define _POSIX_C_SOURCE 200809L

#include "benchmark.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

typedef struct {
    KVStore *store;
    int thread_id;
    int operations;
    int read_percentage;
    int total_keys;

    unsigned long long reads;
    unsigned long long inserts;
    unsigned long long latency_ns;
} ThreadData;

// Calculate time difference in nanoseconds
static unsigned long long time_diff_ns(
    struct timespec start,
    struct timespec end
) {
    return (unsigned long long)(
        (end.tv_sec - start.tv_sec) * 1000000000LL +
        (end.tv_nsec - start.tv_nsec)
    );
}

// Thread workload
static void *worker(void *arg) {

    ThreadData *data = (ThreadData *)arg;

    unsigned int seed =
        (unsigned int)time(NULL) +
        (unsigned int)(data->thread_id * 12345);

    for (int i = 0; i < data->operations; i++) {

        struct timespec start, end;

        int choice = rand_r(&seed) % 100;

        clock_gettime(CLOCK_MONOTONIC, &start);

        if (choice < data->read_percentage) {

            // Read operation
            int key_id = rand_r(&seed) % data->total_keys;

            char key[64];
            char value[256];

            snprintf(key, sizeof(key), "key_%d", key_id);

            kv_store_get(
                data->store,
                key,
                value,
                sizeof(value)
            );

            data->reads++;

        } else {

            // Insert operation
            int key_id =
                data->thread_id * data->operations + i;

            char key[64];
            char value[256];

            snprintf(key, sizeof(key), "key_%d", key_id);

            snprintf(
                value,
                sizeof(value),
                "value_%d_thread_%d",
                i,
                data->thread_id
            );

            if (kv_store_set(data->store, key, value)) {
                data->inserts++;
            }
        }

        clock_gettime(CLOCK_MONOTONIC, &end);

        data->latency_ns += time_diff_ns(start, end);
    }

    return NULL;
}

// Run benchmark
int run_benchmark(
    KVStore *store,
    int thread_count,
    int operations_per_thread,
    int read_percentage,
    BenchmarkResult *result
) {

    if (!store || !result ||
        thread_count <= 0 ||
        operations_per_thread <= 0 ||
        read_percentage < 0 ||
        read_percentage > 100) {
        return 0;
    }

    pthread_t *threads =
        malloc(sizeof(pthread_t) * thread_count);

    ThreadData *data =
        calloc(thread_count, sizeof(ThreadData));

    if (!threads || !data) {
        free(threads);
        free(data);
        return 0;
    }

    memset(result, 0, sizeof(BenchmarkResult));

    int created = 0;

    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < thread_count; i++) {

        data[i].store = store;
        data[i].thread_id = i;
        data[i].operations = operations_per_thread;
        data[i].read_percentage = read_percentage;
        data[i].total_keys =
            thread_count * operations_per_thread;

        if (pthread_create(
            &threads[i],
            NULL,
            worker,
            &data[i]
        ) != 0) {
            break;
        }

        created++;
    }

    for (int i = 0; i < created; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    if (created != thread_count) {
        free(threads);
        free(data);
        return 0;
    }

    unsigned long long total_latency = 0;

    for (int i = 0; i < thread_count; i++) {

        result->total_reads += data[i].reads;
        result->total_inserts += data[i].inserts;
        total_latency += data[i].latency_ns;
    }

    result->total_operations =
        result->total_reads + result->total_inserts;

    result->total_time_sec =
        time_diff_ns(start, end) / 1000000000.0;

    if (result->total_operations > 0) {
        result->average_latency_us =
            (total_latency / (double)result->total_operations)
            / 1000.0;
    }

    if (result->total_time_sec > 0) {
        result->throughput_ops_sec =
            result->total_operations /
            result->total_time_sec;
    }

    free(threads);
    free(data);

    return 1;
}