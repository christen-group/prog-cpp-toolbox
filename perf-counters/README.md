# perf-counters

**Category:** Hardware performance

**C++ entity:** the Linux system call `perf_event_open` (header `<linux/perf_event.h>`, called through `syscall`), controlled with `ioctl` and read with `read`. An operating-system interface, not part of C++. Linux only.

**Algorithm or method:** hardware event counting. The processor's performance monitoring unit (PMU) has a few programmable counters that increment on hardware events. The kernel assigns one counter per opened event; the program resets and enables the counters immediately before the code of interest, disables them after it, and reads the counts. *Instructions per cycle* (IPC) = instructions retired / core cycles.

**Complexity:** a few system calls per measurement; counting itself costs nothing.

## Why it matters

Time says *how long*; counters say *why*. A slow loop with low IPC and many cache misses waits for memory ([memory-latency](../memory-latency/)); one with many branch misses suffers from unpredictable branches ([branch-prediction](../branch-prediction/)); one with high IPC is limited by arithmetic. This tells you which optimisation can help before you try it. It is what the `perf stat` tool does, but from inside the program and around exactly the code you choose.

## Minimal example

`perf-counters.cpp` opens counters for cycles, instructions, branch misses and cache misses, then counts them around the same summation loop on random and on sorted data, and prints the counts and the IPC. If a counter is not available, it says why.

## Measured

Expected on a Linux machine with counters available: millions of branch misses and low IPC for random data, almost no branch misses and much higher IPC for sorted data.

Example output (cloud Linux VM, Clang 18 with libc++; the virtual machine does not expose the hardware counters, so this shows the error handling):

```
cycles         not available: No such file or directory (check /proc/sys/kernel/perf_event_paranoid; virtual machines often hide the counters)
instructions   not available: No such file or directory (check /proc/sys/kernel/perf_event_paranoid; virtual machines often hide the counters)
branch-misses  not available: No such file or directory (check /proc/sys/kernel/perf_event_paranoid; virtual machines often hide the counters)
cache-misses   not available: No such file or directory (check /proc/sys/kernel/perf_event_paranoid; virtual machines often hide the counters)
random data (sum 1914687865):
sorted data (sum 1914687865):
```

## Pitfalls

- Access is controlled by `/proc/sys/kernel/perf_event_paranoid`; values above 2 forbid unprivileged use. `sudo sysctl kernel.perf_event_paranoid=1` allows it for user-space events until the next reboot.
- Virtual machines and containers often do not expose the counters.
- There are only a few hardware counters; opening more events than counters makes the kernel multiplex them, and counts become estimates.
- "cache-misses" means last-level cache misses on most processors; the exact meaning of generic events depends on the processor.
- macOS has no public counter interface; use Instruments with the Counters template there.

## Compiler support

Any C++ compiler on Linux; `std::println` needs C++23.

## Exercises

1. Count the events for the [cache-hierarchy](../cache-hierarchy/) benchmark at 16 kB and at 256 MB.
2. Compare with `perf stat -e cycles,instructions,branch-misses ./perf-counters`.

## References

- `man 2 perf_event_open`
- B. Gregg, *Systems Performance*, 2nd edition, 2020, chapter 6.

## See also

[branch-prediction](../branch-prediction/), [cycle-counters](../cycle-counters/), [cache-hierarchy](../cache-hierarchy/)
