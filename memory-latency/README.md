# memory-latency

**Category:** Hardware performance

**C++ entity:** `std::vector`, `std::shuffle`, `std::chrono::steady_clock`; no special facility.

**Algorithm or method:** three access patterns over an array much larger than the caches: a dependent sequential chain, a dependent random chain (pointer chasing through a random cyclic permutation), and independent random loads with precomputed addresses. The time per load in each case separates the latency of main memory from what hardware prefetching and memory-level parallelism (several outstanding loads at once) recover.

**Complexity:** a fixed number of 20 million loads per pattern; building the random cycle is O(n).

## Why it matters

A load from main memory takes on the order of 100 ns, hundreds of arithmetic operations. Code is fast either because its data are in cache ([cache-hierarchy](../cache-hierarchy/)) or because its access pattern lets the hardware hide the latency: sequential (prefetching) or independent (overlapping). Linked structures, such as trees, lists and graphs stored as pointers, defeat both. That is one reason grids stored as flat arrays are so much faster than pointer-based structures.

## Minimal example

`memory-latency.cpp` allocates 256 MB of indices and measures nanoseconds per load for the three patterns, then estimates how many independent loads overlap on average.

## Measured

Expected: a few ns per load sequentially, around 100 ns or more for dependent random loads, and several times less for independent random loads.

Example output (cloud Linux VM, Clang 18 with libc++):

```
array: 256 MB
dependent loads, sequential:      5.39 ns per load (prefetcher hides latency)
dependent loads, random:        200.00 ns per load (full memory latency)
independent loads, random:       15.26 ns per load (several loads in flight)
loads overlapping on average:     13.1
```

## Pitfalls

- The independent-load loop also reads `idx` sequentially, which costs a little; it is prefetched and does not change the picture.
- TLB misses add to the random-access costs; huge pages reduce them.
- Results on virtual machines and shared servers vary with other workloads.

## Compiler support

GCC and Clang (the `asm volatile` barriers); `std::println` needs C++23.

## Exercises

1. Add a dependent chain with a constant stride of 4096 bytes; does the prefetcher still help?
2. Run several copies of the program at the same time and watch the latencies.

## References

- U. Drepper, "What Every Programmer Should Know About Memory", 2007, https://people.freebsd.org/~lstewart/articles/cpumemory.pdf

## See also

[cache-hierarchy](../cache-hierarchy/), [memory-bandwidth](../memory-bandwidth/)
