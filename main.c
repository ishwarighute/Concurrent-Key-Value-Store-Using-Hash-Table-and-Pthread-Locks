#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>

#include "kv_store.h"
#include "benchmark.h"

int main(int argc, char *argv[]) {

    int thread_count = 4;
    int operations = 100000;
    int read_percentage = 80;

    // Read command-line arguments
    if (argc > 1)
        thread_count = atoi(argv[1]);

    if (argc > 2)
        operations = atoi(argv[2]);

    if (argc > 3)
        read_percentage = atoi(argv[3]);

    if (thread_count <= 0 ||
        operations <= 0 ||
        read_percentage < 0 ||
        read_percentage > 100) {

        printf("Invalid input arguments.\n");
        printf("Usage: ./kvstore [threads] [operations] [read_percentage]\n");
        return 1;
    }

    KVStore store;

    printf("\n");
    printf("====================================\n");
    printf(" CONCURRENT KEY VALUE STORE\n");
    printf("====================================\n");

    // Initialize store
    if (!kv_store_init(&store)) {
        printf("Failed to initialize key-value store.\n");
        return 1;
    }

    printf("Key-value store initialized successfully!\n");

    printf("\nStarting Benchmark...\n");

    BenchmarkResult result;

    if (!run_benchmark(
        &store,
        thread_count,
        operations,
        read_percentage,
        &result
    )) {

        printf("Benchmark failed.\n");
        kv_store_destroy(&store);
        return 1;
    }

    // Display results
    printf("\n");
    printf("========== BENCHMARK RESULTS ==========\n");

    printf("Number of Threads       : %d\n", thread_count);

    printf("Operations Per Thread  : %d\n", operations);

    printf("Total Operations       : %llu\n",
           result.total_operations);

    printf("Total Reads            : %llu\n",
           result.total_reads);

    printf("Total Inserts          : %llu\n",
           result.total_inserts);

    printf("Total Time             : %.6f seconds\n",
           result.total_time_sec);

    printf("Average Latency        : %.3f microseconds\n",
           result.average_latency_us);

    printf("Throughput             : %.2f operations/second\n",
           result.throughput_ops_sec);

    printf("=======================================\n");

    // Clean up
    kv_store_destroy(&store);

    printf("\nProgram completed successfully!\n");

    return 0;
}