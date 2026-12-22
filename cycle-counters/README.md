# cycle-counters

**Category:** Time measurement; Hardware performance

**C++ entity:** compiler intrinsic `__rdtsc()` from `<x86intrin.h>` (x86-64), inline assembler reading the system register `cntvct_el0` (ARM64). Not part of the C++ standard.

**Algorithm or method:** reading a hardware counter that increments at a fixed rate. Durations are differences of two readings, converted to time by the counter's rate, which the program measures against `steady_clock`.

**Complexity:** one reading costs some tens of cycles on x86-64; much less than a `steady_clock` call on some systems, but not free.

## Why it matters

For very short code sections, a hardware counter has finer resolution than a system clock. It is also what profilers and benchmark libraries use internally. Knowing what it does and does not count avoids a common misunderstanding: on current x86 processors, `rdtsc` counts at a constant nominal rate, *not* the cycles the core actually executed (those are counted by [perf-counters](../perf-counters/)).

## Minimal example

`cycle-counters.cpp` selects the counter for the processor at compile time, measures its rate over 200 ms of `steady_clock`, measures the cost of one reading, and times 1000 dependent multiplications in ticks and nanoseconds.

## Measured

Expected on x86-64: a rate near the processor's nominal frequency (GHz). On Apple silicon: 24 MHz, so one tick is about 42 ns, coarser than `steady_clock`.

Example output (cloud Linux VM, x86-64, Clang 18 with libc++):

```
counter: rdtsc (x86-64 time-stamp counter)
measured counter rate: 2100.0 MHz
one reading takes about 30.7 ticks = 14.6 ns
1000 dependent multiplications: 5172 ticks = 2463 ns (sink 2)
```

## Pitfalls

- `rdtsc` is not serialising: the processor may execute it before earlier instructions finish. For precise short measurements use `__rdtscp` or fences.
- On old processors or in some virtual machines the TSC is not constant or not synchronised between cores.
- For anything longer than microseconds, [chrono-timing](../chrono-timing/) is simpler and portable.

## Compiler support

GCC and Clang on x86-64 and ARM64.

## Exercises

1. Replace `__rdtsc()` by `__rdtscp(&aux)` and compare the cost per reading.
2. Time the multiplications with `steady_clock` instead and compare the resolution.

## References

- Intel, *Intel 64 and IA-32 Architectures Software Developer's Manual*, instruction RDTSC.
- Arm, *Arm Architecture Reference Manual*, generic timer, CNTVCT_EL0.

## See also

[chrono-timing](../chrono-timing/), [perf-counters](../perf-counters/)
