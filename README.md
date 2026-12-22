# prog-cpp-toolbox

Small, standalone C++ examples of the tools behind fast and reproducible scientific computing: data layout, time and memory measurement, hardware performance, parallelism, reproducibility and the compiler. Each entry is one folder with a short program, a Makefile and a README that says what the tool is in computer-science terms, why it matters, what the program measures, and what to watch out for.

Entries are added as they come up and are listed alphabetically; the categories below group them by topic. An entry can appear under more than one category.

## Using an entry

```
cd mdspan
make
./mdspan
```

All entries need C++23: Apple clang (Xcode 16 or later), Clang 18 or later with libc++, or GCC 15 or later. On Ubuntu 24.04, whose GCC 13 lacks parts of C++23, install `clang`, `libc++-18-dev` and `libc++abi-18-dev` and build with `make CXX=clang++ STDLIB=-stdlib=libc++` (add `-fexperimental-library` to `STDLIB` for `jthread-scaling`, which libc++ 18 still marks as experimental). `make` in the top folder builds every entry; `make check` checks that this list matches the folders.

Each folder is self-contained: copy it, and it builds on its own.

## Entries by category

### Data layout and views

- [alignment](alignment/): alignment, padding and struct size; `alignas` and cache lines
- [aos-soa](aos-soa/): array of structs versus struct of arrays, measured
- [mdspan](mdspan/): multidimensional array view `std::mdspan` on contiguous data
- [span](span/): one-dimensional array view `std::span`

### Time measurement

- [chrono-timing](chrono-timing/): timing with `std::chrono::steady_clock`: resolution, warm-up, median
- [cycle-counters](cycle-counters/): processor time-stamp counters (`rdtsc`, `cntvct_el0`)
- [do-not-optimize](do-not-optimize/): keeping the compiler from deleting the work you time

### Memory measurement

- [allocation-counting](allocation-counting/): counting heap allocations by replacing `operator new`
- [peak-memory](peak-memory/): current and peak resident memory of a process; demand paging
- [pmr](pmr/): polymorphic memory resources; an arena allocator with `std::pmr`

### Hardware performance

- [branch-prediction](branch-prediction/): cost of unpredictable branches; branch-free code
- [cache-hierarchy](cache-hierarchy/): cache sizes and latencies made visible by pointer chasing
- [cycle-counters](cycle-counters/): processor time-stamp counters
- [false-sharing](false-sharing/): threads slowing each other down through a shared cache line
- [memory-bandwidth](memory-bandwidth/): STREAM triad, one thread and all threads
- [memory-latency](memory-latency/): main-memory latency, prefetching and memory-level parallelism
- [perf-counters](perf-counters/): hardware event counters with Linux `perf_event_open`

### Parallelism and vectorisation

- [atomics](atomics/): shared atomic counter, mutex, and local accumulation compared
- [auto-vectorisation](auto-vectorisation/): which loops the compiler turns into SIMD code, and why not
- [false-sharing](false-sharing/): padding per-thread data to separate cache lines
- [jthread-scaling](jthread-scaling/): parallel speedup with `std::jthread` and Amdahl's law
- [memory-bandwidth](memory-bandwidth/): bandwidth against the number of threads

### Reproducibility and correctness

- [floating-point](floating-point/): non-associative addition, Kahan and pairwise summation, `-ffast-math`
- [random-across-libraries](random-across-libraries/): engines are portable, distributions are not
- [sanitizers](sanitizers/): AddressSanitizer, UndefinedBehaviorSanitizer and ThreadSanitizer

### Compiler and build

- [auto-vectorisation](auto-vectorisation/): vectorisation reports of GCC and Clang
- [constexpr](constexpr/): computing at compile time with `constexpr`, `consteval` and `static_assert`
- [optimisation-flags](optimisation-flags/): `-O0` to `-O3`, `-march=native` and profile-guided optimisation
- [print-format](print-format/): type-safe output with `std::format` and `std::print`
- [sanitizers](sanitizers/): compiler instrumentation for finding bugs

## Adding an entry

1. Create a folder named after the tool, in lower case with hyphens (the C++ name where there is one).
2. Copy [ENTRY_TEMPLATE.md](ENTRY_TEMPLATE.md) to the folder as `README.md` and fill in every section; add the program and a Makefile (copy one from an existing entry).
3. Add a line under each fitting category above, keeping each list alphabetical.
4. Run `make check`.

## Licence

MIT, see [LICENSE](LICENSE).
