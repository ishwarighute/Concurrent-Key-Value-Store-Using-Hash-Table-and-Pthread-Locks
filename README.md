# Concurrent Key-Value Store Using Hash Table and Pthread Locks

## 1. Introduction

The Concurrent Key-Value Store is a C programming project
that stores and retrieves data using a hash table.

It uses Pthread read-write locks to provide thread safety
when multiple threads access shared data.

## 2. Objectives

- Implement a hash table from scratch.
- Perform key-value insertion and searching.
- Support multiple threads.
- Use Pthread read-write locks.
- Measure average latency.
- Calculate throughput.
- Analyze performance and scalability.

## 3. Technologies Used

- Programming Language: C
- IDE: Visual Studio Code
- Data Structure: Hash Table
- Threading: POSIX Pthreads
- Compiler: GCC
- Build Tool: Makefile

## 4. Main Features

1. Hash Table Implementation
2. Insert Key-Value Pairs
3. Search Key-Value Pairs
4. Thread-Safe Operations
5. Concurrent Read Operations
6. Performance Benchmarking
7. Latency Calculation
8. Throughput Calculation

## 5. Project Structure

Concurrent-Key-Value-Store/

- main.c
- hash_table.h
- hash_table.c
- kv_store.h
- kv_store.c
- benchmark.h
- benchmark.c
- Makefile
- results.txt
- README.md

## 6. How to Compile

Open the terminal and execute:

make

## 7. How to Run

./kvstore

## 8. Custom Benchmark

./kvstore 4 100000 80

Arguments:

- 4 = Number of threads
- 100000 = Operations per thread
- 80 = Read percentage

## 9. Performance Metrics

Average Latency:
Average time taken by each operation.

Throughput:
Number of operations completed per second.

## 10. Conclusion

This project demonstrates the implementation
of a concurrent key-value store using a hash table
and Pthread read-write locks.

It helps understand multithreading, synchronization,
data structures and performance benchmarking.