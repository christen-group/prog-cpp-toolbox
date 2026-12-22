# peak-memory

**Category:** Memory measurement

**C++ entity:** POSIX `getrusage` (`<sys/resource.h>`), Linux `/proc/self/statm`, macOS `task_info` (`<mach/mach.h>`). Operating-system interfaces, not part of the C++ standard.

**Algorithm or method:** querying the operating system's accounting of the process. *Resident set size* (RSS): the number of physical memory pages the process currently occupies, times the page size. *Maximum RSS*: the largest RSS reached so far.

**Complexity:** one system call per query.

## Why it matters

How large a simulation can run is set by its peak memory, not by what the code allocates on paper. Measuring it from inside the program lets each run report its own requirement, for example in the output file of a campaign. The example also shows *demand paging*: allocated memory costs nothing until it is touched.

## Minimal example

`peak-memory.cpp` reports current and peak RSS at start, after `malloc` of 400 MB, after writing to half and then all of it, after `free`, and after creating a `std::vector` of the same size.

## Measured

Expected: almost no change after `malloc`; +200 MB after touching half, +400 MB after touching all; current RSS drops after `free` but the peak stays; the vector costs 400 MB at once because it writes its initial values.

Example output (cloud Linux VM, Clang 18 with libc++):

```
at start                                   current     2.9 MB, peak     3.0 MB
after malloc of 400 MB (not touched)       current     3.2 MB, peak     3.1 MB
after writing to the first half            current   193.9 MB, peak   193.8 MB
after writing to all of it                 current   384.6 MB, peak   384.6 MB
after free                                 current     3.2 MB, peak   384.6 MB
after std::vector<double>(n, 0.0)          current   384.6 MB, peak   384.6 MB
```

## Pitfalls

- `ru_maxrss` is in kilobytes on Linux but in bytes on macOS.
- `free` may keep small blocks inside the process for reuse, so current RSS does not always drop.
- Memory-mapped files and shared libraries count towards RSS.
- An optimising compiler may delete an allocation that is never read, together with its writes. The example uses a small barrier, `escape`, to prevent this; without it, Clang removes the whole 400 MB (see [do-not-optimize](../do-not-optimize/)).

## Compiler support

Linux and macOS with any C++ compiler; `std::println` needs C++23.

## Exercises

1. Allocate with `new double[n]` instead of `malloc` and compare.
2. Add the peak memory to the output of one of your simulation programs.

## References

- `man 2 getrusage`; `man 5 proc` (section /proc/pid/statm).

## See also

[allocation-counting](../allocation-counting/), [pmr](../pmr/)
