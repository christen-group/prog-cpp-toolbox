# allocation-counting

**Category:** Memory measurement

**C++ entity:** replaceable global allocation functions `operator new(std::size_t)` and `operator delete(void*)`, header `<new>`; `std::atomic` counters.

**Algorithm or method:** instrumentation by interposition: the program's own definitions of the global allocation functions replace the library's, count each call and its size, and forward to `malloc` and `free`.

**Complexity:** one atomic addition per allocation.

## Why it matters

Heap allocation is slow compared with arithmetic, can fragment memory, and serialises threads in some allocators. Code that allocates in an inner loop is a common hidden cost. Counting allocations shows where they happen, for example a vector growing step by step, or a node-based container like `std::map` allocating once per element.

## Minimal example

`allocation-counting.cpp` replaces `operator new` and `operator delete`, then counts allocations and bytes for: a vector filled with `push_back` without and with `reserve`; a short and a long string; a `std::map` with 100,000 entries and a sorted vector of the same pairs.

## Measured

Expected: without `reserve` about 20 allocations for a million elements (capacity doubles each time) and about twice the final memory in total; with `reserve` exactly one. The short string needs no allocation (small-string optimisation), the long one needs one. The map needs one allocation per element, the vector one in total.

Example output (cloud Linux VM, Clang 18 with libc++):

```
vector: push_back 1e6 ints, no reserve             21 allocations,    8388604 bytes
vector: push_back 1e6 ints, after reserve           1 allocations,    4000000 bytes
string of 10 characters                             0 allocations,          0 bytes
string of 100 characters                            1 allocations,        104 bytes
std::map<int, int>: 1e5 insertions             100000 allocations,    4000000 bytes
sorted vector of pairs: 1e5 elements                1 allocations,     800000 bytes
```

## Pitfalls

- Only `new` is counted here; `malloc` called directly, and the array and aligned forms of `operator new`, need their own replacements.
- Replacing `operator new` affects the whole program, including libraries.
- How much the small-string optimisation holds differs between standard libraries (about 15 characters in libstdc++, 22 in libc++).

## Compiler support

Any C++ compiler; `std::println` needs C++23.

## Exercises

1. Count the allocations of `std::unordered_map` with and without `reserve`.
2. Find the longest string that needs no allocation in your standard library.

## References

- cppreference, replaceable allocation functions: https://en.cppreference.com/w/cpp/memory/new/operator_new

## See also

[pmr](../pmr/), [peak-memory](../peak-memory/)
