# false-sharing

**Category:** Hardware performance; Parallelism and vectorisation

**C++ entity:** `std::atomic<long>`, `alignas(64)`, `std::thread`.

**Algorithm or method:** a contention microbenchmark. Several threads each increment only their own counter; the counters are stored either contiguously (several in one cache line) or padded so that each occupies its own 64-byte cache line. Cache-coherence protocols (such as MESI) track ownership per cache line, not per variable, so writes to different variables in the same line force the line to move between cores.

**Complexity:** the same number of increments in both cases; the difference is in coherence traffic, which grows with the number of threads writing to one line.

## Why it matters

Parallel simulations often give each thread its own accumulator: a partial sum, a histogram, an event counter. If these sit side by side in an array, the threads silently compete for the same cache lines and the parallel code can be slower than the serial one. Padding (or keeping accumulators in local variables and combining them at the end) removes the problem.

## Minimal example

`false-sharing.cpp` starts up to eight threads (at least two), each incrementing its own atomic counter 50 million times, once with the counters packed and once padded to 64 bytes each, and compares the times.

## Measured

Expected: the padded version several times faster; the gap grows with the number of threads and cores.

Example output (cloud Linux VM with 2 virtual cores, Clang 18 with libc++):

```
threads: 2, increments per thread: 50000000
sizeof(Packed) = 8, sizeof(Padded) = 64
counters side by side (shared cache line):    711.8 ms
counters padded to 64 bytes:                  311.5 ms (2.3 times faster)
```

## Pitfalls

- The cache-line size is 64 bytes on x86-64 and most ARM cores, but 128 bytes for some purposes on Apple silicon; `std::hardware_destructive_interference_size` gives the value where the standard library provides it.
- Padding costs memory; for many small counters, local accumulation and one combination step at the end is often better.

## Compiler support

C++11 threads and atomics; `std::println` needs C++23. Link with `-pthread` on Linux.

## Exercises

1. Replace the atomic counter by a plain `long` and `-O2`; why does the effect disappear? (Hint: the compiler keeps the counter in a register.)
2. Accumulate in a local variable inside each thread and write it to the counter once at the end.

## References

- H. Sutter, "Eliminate False Sharing", Dr. Dobb's Journal, 2009.

## See also

[alignment](../alignment/), [atomics](../atomics/), [jthread-scaling](../jthread-scaling/)
