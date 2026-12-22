# memory-bandwidth

**Category:** Hardware performance; Parallelism and vectorisation

**C++ entity:** `std::vector`, `std::thread`, `std::chrono::steady_clock`.

**Algorithm or method:** the STREAM triad, a[i] = b[i] + s · c[i], over arrays far larger than the caches (J. McCalpin's STREAM benchmark). Bandwidth = bytes moved per run (two reads and one write of 8 bytes per element, as STREAM counts them) divided by the best of ten runs. The arrays are split into contiguous parts, one per thread.

**Complexity:** O(n) per run; two floating-point operations per 24 bytes, so the run time is set by memory bandwidth.

## Why it matters

Most simulation kernels, such as updating a lattice, summing a field or a stencil sweep, move many bytes per arithmetic operation and are limited by memory bandwidth. Knowing the machine's bandwidth for one thread and for all threads tells you the best speed such a kernel can reach, and how much parallelism can help: one thread usually cannot saturate the memory system, but a few threads can.

## Minimal example

`memory-bandwidth.cpp` allocates three arrays of 320 MB, runs the triad ten times with one thread and ten times with all hardware threads, and reports the bandwidth of the best run of each.

## Measured

Expected: some 10–20 GB/s for one thread; several times more with all threads on a workstation with several memory channels (a 2019 Mac Pro has six), but far less than linear in the number of threads.

Example output (cloud Linux VM with 2 virtual cores, Clang 18 with libc++):

```
arrays: 3 x 320 MB, hardware threads: 2
triad,   1 thread(s):    14.7 GB/s
triad,   2 thread(s):    26.5 GB/s
(check a[0] = 7)
```

## Pitfalls

- The first touch of the arrays happens on the main thread; on machines with several memory nodes (NUMA), each thread should initialise its own part.
- Hardware counts more traffic than STREAM's 24 bytes per element: the write normally also reads the cache line first ("write-allocate").
- Thread creation is part of each timed run; for small arrays, use a pool of threads that persists.

## Compiler support

C++11 threads; `std::println` needs C++23. Link with `-pthread` on Linux.

## Exercises

1. Run with 1, 2, 4, … threads and plot bandwidth against the number of threads.
2. Initialise each part of the arrays in its own thread and compare (matters on multi-socket machines).

## References

- J. D. McCalpin, STREAM: Sustainable Memory Bandwidth in High Performance Computers, https://www.cs.virginia.edu/stream/

## See also

[memory-latency](../memory-latency/), [jthread-scaling](../jthread-scaling/), [aos-soa](../aos-soa/)
