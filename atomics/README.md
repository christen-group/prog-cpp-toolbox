# atomics

**Category:** Parallelism and vectorisation

**C++ entity:** class template `std::atomic<T>` (header `<atomic>`, C++11) with `fetch_add` and memory orders; `std::mutex` and `std::lock_guard` (header `<mutex>`).

**Algorithm or method:** four ways for threads to update a shared count. An *atomic read-modify-write* (`fetch_add`) is a single indivisible hardware instruction (for example `lock xadd` on x86-64) that gives correct results but forces the cache line to move between cores at every update. A *mutex* serialises a critical section through a lock. *Local accumulation with a final reduction*: each thread works on private data and combines once. An unprotected update (load, add, store) by several threads is a *data race*: updates are lost, and in C++ the behaviour is undefined.

**Complexity:** the same number of events in each version; the shared versions pay a coherence or locking cost per event, the local version once per thread.

## Why it matters

Parallel simulations constantly count and accumulate: events, histograms, sums of observables. Done naively, with a shared counter, the parallel program can be slower than the serial one, or wrong. The local-then-combine pattern is both correct and fast, and the same idea underlies parallel reductions in OpenMP and `std::reduce`.

## Minimal example

`atomics.cpp` lets each thread count the multiples of 3 among 20 million numbers, in the four ways, and prints time and result for each.

## Measured

Expected: the shared atomic and the mutex much slower than local accumulation; the unprotected counter gives a wrong (too small) count.

Example output (cloud Linux VM with 2 virtual cores, Clang 18 with libc++):

```
threads: 2, numbers per thread: 20000000, expected count: 13333334
1. shared atomic, every event:     352.1 ms, count 13333334
2. shared counter with mutex:      906.2 ms, count 13333334
3. local count, combined once:      11.1 ms, count 13333334
4. unprotected shared counter:      19.0 ms, count 8355412 (wrong: lost updates)
```

## Pitfalls

- `volatile` does not make anything thread-safe; it only stops the compiler from removing or merging accesses.
- `std::memory_order_relaxed` is enough for counters whose value is only read after all threads have joined; synchronising other data needs stronger orders.
- Even correctly atomic counters suffer from [false sharing](../false-sharing/) if several of them share a cache line.
- ThreadSanitizer detects the data race in version 4 (see [sanitizers](../sanitizers/)).

## Compiler support

C++11; `std::println` needs C++23. Link with `-pthread` on Linux.

## Exercises

1. Replace version 3 by `std::reduce` with `std::execution::par` over a vector of numbers.
2. Build with `-fsanitize=thread` and run; read the report on version 4.

## References

- cppreference: https://en.cppreference.com/w/cpp/atomic/atomic
- A. Williams, *C++ Concurrency in Action*, 2nd edition, 2019.

## See also

[false-sharing](../false-sharing/), [jthread-scaling](../jthread-scaling/), [sanitizers](../sanitizers/)
