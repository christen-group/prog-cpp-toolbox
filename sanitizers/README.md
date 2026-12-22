# sanitizers

**Category:** Reproducibility and correctness; Compiler and build

**C++ entity:** compiler instrumentation flags `-fsanitize=address`, `-fsanitize=undefined` and `-fsanitize=thread` (GCC and Clang), with run-time libraries that report errors.

**Algorithm or method:** dynamic program analysis by compile-time instrumentation. *AddressSanitizer* (ASan) surrounds heap, stack and global objects with poisoned "red zones" recorded in a shadow memory (one shadow byte per 8 bytes of application memory), keeps freed memory poisoned in a quarantine for a while, and checks every load and store against the shadow. *UndefinedBehaviorSanitizer* (UBSan) inserts checks before operations whose result may be undefined, such as signed overflow, invalid shifts and misaligned pointers. *ThreadSanitizer* (TSan) records, for each memory location, recent accesses with vector clocks and reports two accesses from different threads, at least one a write, that are not ordered by synchronisation (a happens-before race detector).

**Complexity:** run time about 2× slower with ASan, 5–15× with TSan, little with UBSan; memory 2–3× with ASan, 5–10× with TSan.

## Why it matters

Out-of-bounds writes, use after free, signed overflow and data races are undefined behaviour in C++: the program may crash, give wrong results, or seem to work, and change behaviour with the compiler or the optimisation level. In a simulation, such a bug can silently corrupt results. Running the test suite once with each sanitizer catches most of them at the line where they happen.

## Minimal example

`sanitizers.cpp` contains four bugs, selected by a command-line argument: a write past the end of a vector's array, a read after `delete[]`, a signed integer overflow, and a data race between two threads. The Makefile builds three versions, one per sanitizer; `make demo` runs each bug with its sanitizer.

## Measured

Each run should end with a report naming the error type and the source line. Run without a sanitizer (build the program with plain `c++ -std=c++23 sanitizers.cpp`), the same bugs usually pass silently.

Example output, first lines of each report (cloud Linux VM, Clang 18 with libc++, `make demo`):

```
$ ./sanitizers-address heap-overflow
==PID==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x...
SUMMARY: AddressSanitizer: heap-buffer-overflow sanitizers.cpp:21:11 in heap_overflow()
$ ./sanitizers-address use-after-free
==PID==ERROR: AddressSanitizer: heap-use-after-free on address 0x...
SUMMARY: AddressSanitizer: heap-use-after-free sanitizers.cpp:28:12 in use_after_free()
$ ./sanitizers-undefined signed-overflow
sanitizers.cpp:33:35: runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'
SUMMARY: UndefinedBehaviorSanitizer: undefined-behavior sanitizers.cpp:33:35 
$ ./sanitizers-thread data-race
WARNING: ThreadSanitizer: data race (pid=PID)
SUMMARY: ThreadSanitizer: data race sanitizers.cpp:40:58 in data_race()::$_1::operator()() const
```

## Pitfalls

- AddressSanitizer and ThreadSanitizer cannot be combined in one build.
- Sanitizers find only bugs on paths the program actually executes; run them on tests that exercise the code.
- TSan reports races, not all concurrency bugs (deadlocks partly, logic errors not at all).
- Optimisation can remove a buggy access before the sanitizer sees it; build with `-O1` and `-g` as here.

## Compiler support

GCC and Clang on Linux; Apple clang on macOS supports address, undefined and thread. On Ubuntu, Clang needs the run-time libraries from the package `libclang-rt-18-dev` (matching your Clang version).

## Exercises

1. Run the test suite of one of your projects with `-fsanitize=address,undefined`.
2. Fix the data race twice, with `std::atomic<int>` and with a `std::mutex`, and confirm that TSan is quiet.

## References

- Clang AddressSanitizer: https://clang.llvm.org/docs/AddressSanitizer.html
- Clang ThreadSanitizer: https://clang.llvm.org/docs/ThreadSanitizer.html
- K. Serebryany et al., "AddressSanitizer: A Fast Address Sanity Checker", USENIX ATC 2012.

## See also

[atomics](../atomics/), [optimisation-flags](../optimisation-flags/)
