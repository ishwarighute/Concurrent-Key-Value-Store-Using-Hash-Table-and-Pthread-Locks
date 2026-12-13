#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "kv_store.h"

typedef struct {
    unsigned long long total_operations;
    unsigned long long total_reads;
    unsigned long long total_inserts;
    double average_latency_us;
    double throughput_ops_sec;
    double total_time_sec;
} BenchmarkResult;

int run_benchmark(
    KVStore *store,
    int thread_count,
    int operations_per_thread,
    int read_percentage,
    BenchmarkResult *result
);

#endif