# cache-hierarchy

**Category:** Hardware performance

**C++ entity:** `std::vector` of cache-line-aligned structs, `std::shuffle`, `std::chrono::steady_clock`; no special facility.

**Algorithm or method:** pointer-chasing microbenchmark. A random cyclic permutation of n cache-line-sized nodes is built, each node holding the index of the next. Following the cycle makes every load depend on the result of the previous one, so loads cannot overlap and hardware prefetchers cannot predict the next address. The average time per load, plotted against the size of the working set, shows one plateau per cache level and steps at the cache sizes.

**Complexity:** O(n) to build the cycle, then a fixed number of 20 million dependent loads per working-set size.

## Why it matters

Whether a simulation's data fit into L2 or L3 cache can change its speed by an order of magnitude. Knowing the cache sizes and latencies of the machine you run on tells you which lattice sizes are "cheap" and when blocking or a more compact layout pays off. It explains, for example, why the cost per cell of a cellular automaton rises with lattice size.

## Minimal example

`cache-hierarchy.cpp` doubles the working set from 4 kB to 512 MB, builds a random cycle through it, and reports the nanoseconds per dependent load.

## Measured

Expected: about 1 ns while the set fits into L1 (typically 32–48 kB), a few ns in L2 (0.5–2 MB), 10–20 ns in L3 (tens of MB), and around 80–120 ns from main memory. The exact step positions are the cache sizes of your processor.

Example output (cloud Linux VM, Clang 18 with libc++):

```
 working set   ns per load
        4 kB          1.83
        8 kB          1.76
       16 kB          1.90
       32 kB          1.86
       64 kB          5.22
      128 kB          5.30
      256 kB          5.54
      512 kB          6.56
        1 MB         20.01
        2 MB         50.63
        4 MB         56.94
        8 MB         75.80
       16 MB        167.90
       32 MB        169.14
       64 MB        174.53
      128 MB        186.84
      256 MB        209.97
      512 MB        212.75
```

## Pitfalls

- Translation lookaside buffer (TLB) misses add to the cost for large sets and can blur the steps; huge pages reduce them.
- On a virtual machine or a shared server, other workloads share the L3 cache.
- Sequential access shows almost no steps, because the prefetchers hide the latency; that is the point of [memory-latency](../memory-latency/).

## Compiler support

GCC and Clang (the `asm volatile` barrier); `std::println` needs C++23.

## Exercises

1. Plot the output on logarithmic axes and read off the cache sizes; compare with `sysctl -a | grep cache` (macOS) or `lscpu` (Linux).
2. Remove `alignas(64)` from `Node` so that eight nodes share a cache line, and explain the change.

## References

- U. Drepper, "What Every Programmer Should Know About Memory", 2007, https://people.freebsd.org/~lstewart/articles/cpumemory.pdf

## See also

[memory-latency](../memory-latency/), [memory-bandwidth](../memory-bandwidth/), [mdspan](../mdspan/)
