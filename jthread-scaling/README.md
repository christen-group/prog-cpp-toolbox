# jthread-scaling

**Category:** Parallelism and vectorisation

**C++ entity:** class `std::jthread` (header `<thread>`, C++20): a thread that joins automatically in its destructor and supports cooperative cancellation through `std::stop_token`.

**Algorithm or method:** strong-scaling measurement. A fixed amount of work, part of it serial, is split evenly among p threads, and the speedup S(p) = T(1) / T(p) is compared with Amdahl's law, S(p) = 1 / (s + (1 − s) / p) for serial fraction s. The workload is a Monte Carlo estimate of π, embarrassingly parallel, with an independent random generator per thread.

**Complexity:** the parallel part takes O(n / p) per thread; the serial part stays O(s · n) whatever p is, which caps the speedup at 1 / s.

## Why it matters

Before parallelising a simulation, Amdahl's law tells you what to expect: with 5 % serial work, even infinitely many cores give at most a speedup of 20. Measuring S(p) on your machine shows how close you come, and where memory bandwidth ([memory-bandwidth](../memory-bandwidth/)), hyper-threading or frequency changes make reality worse. `std::jthread` is the safer default over `std::thread`, since forgetting `join` cannot crash the program.

## Minimal example

`jthread-scaling.cpp` estimates π from 100 million random points, 5 % of them computed serially, the rest split among 1, 2, 4, … threads up to the number of hardware threads. For each p it prints time, measured speedup, Amdahl's prediction and the estimate of π.

## Measured

Expected: measured speedup close to Amdahl's prediction while p does not exceed the number of physical cores; beyond that (hyper-threads), less.

Example output (cloud Linux VM with 2 virtual cores, Clang 18 with libc++):

```
hardware threads: 2, serial fraction of the work: 0.05
 threads   time (s)   speedup    Amdahl         pi
       1      0.875      1.00      1.00   3.141700
       2      0.464      1.88      1.90   3.141673
```

## Pitfalls

- Each thread needs its own random generator; sharing one is a data race, and locking it serialises the threads.
- Seeds 1000 + t give different streams in practice, but not provably independent ones; for rigorous work use a counter-based generator or jump-ahead.
- Hyper-threads share a core's arithmetic units; compute-bound code gains little from them.
- With libc++ 18 (Ubuntu 24.04), `std::jthread` needs `-fexperimental-library`; Apple clang and newer libc++ do not.

## Compiler support

C++20; `std::println` needs C++23. Link with `-pthread` on Linux.

## Exercises

1. Set the serial fraction to 0 and to 0.2 and compare with Amdahl's law.
2. Run with more threads than hardware threads; what happens to the time?

## References

- G. M. Amdahl, "Validity of the single processor approach to achieving large scale computing capabilities", AFIPS Conference Proceedings 30, 483–485, 1967.
- cppreference: https://en.cppreference.com/w/cpp/thread/jthread

## See also

[memory-bandwidth](../memory-bandwidth/), [false-sharing](../false-sharing/), [atomics](../atomics/)
