# chrono-timing

**Category:** Time measurement

**C++ entity:** `std::chrono::steady_clock`, `std::chrono::duration`, header `<chrono>`, C++11.

**Algorithm or method:** wall-clock timing by differences of a monotonic clock, repeated, with the first run (warm-up) reported separately and the remaining runs summarised by order statistics (minimum, median, maximum). The median is robust against outliers from interrupts or other processes; the minimum estimates the undisturbed cost.

**Complexity:** reading the clock costs some tens of nanoseconds; durations much shorter than about a microsecond cannot be timed individually and must be repeated in a loop.

## Why it matters

Every performance claim rests on a time measurement. The common mistakes are using a clock that can jump, timing a single run, including the warm-up, and timing something shorter than the clock's resolution.

## Minimal example

`chrono-timing.cpp` prints whether each clock is steady, measures the smallest step `steady_clock` shows, then times 31 runs of allocating and summing 32 MB: the first run separately, the other 30 as minimum, median, mean and maximum.

## Measured

Expected: `steady_clock` is steady, `system_clock` is not; a step of some tens of nanoseconds; a first run clearly slower than the median (fresh memory pages); a maximum noticeably above the median.

Example output (cloud Linux VM, Clang 18 with libc++):

```
steady_clock steady: true, system_clock steady: false, high_resolution_clock steady: true
steady_clock tick: 1 ns nominal, smallest observed step: 23 ns
first run: 16.751 ms
next 30 runs: min 5.559, median 7.587, mean 7.441, max 9.690 ms
(result 1.24e+08, printed so that the work cannot be optimised away)
```

## Pitfalls

- `high_resolution_clock` is an alias for one of the other clocks and may not be steady; do not use it for durations.
- The compiler may delete a computation whose result is never used, and the timing then measures nothing; see [do-not-optimize](../do-not-optimize/).
- Frequency scaling (turbo, power saving) changes timings between runs; let the machine settle, or repeat.

## Compiler support

C++11; `std::println` needs C++23.

## Exercises

1. Time the same workload with a vector allocated once outside the loop, and compare with the first run.
2. Plot the 30 run times; is the distribution symmetric?

## References

- cppreference: https://en.cppreference.com/w/cpp/chrono/steady_clock

## See also

[do-not-optimize](../do-not-optimize/), [cycle-counters](../cycle-counters/), [peak-memory](../peak-memory/)
