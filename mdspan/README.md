# mdspan

**Category:** Data layout and views

**C++ entity:** class template `std::mdspan<T, Extents, LayoutPolicy, AccessorPolicy>`, header `<mdspan>`, C++23. Although technically a class, it is a non-owning view with no behaviour beyond index mapping, so it fits a data-oriented style: the data stay in a plain container, and the view only describes how to index them.

**Data structure:** multidimensional array view. It maps a multi-index (i₀, …, i_{d−1}) to an offset in a contiguous one-dimensional array through a layout mapping. In two dimensions, row-major order (`layout_right`, the default) gives offset = r · cols + c; column-major order (`layout_left`) gives offset = c · rows + r. A view consists of a pointer to the first element, the extents (the size of each dimension) and the mapping. It owns no memory: copying a view copies the pointer and the extents, not the data.

**Complexity:** element access O(1), with d − 1 multiplications and additions; no bounds checking. Creating or copying a view O(1).

## Why it matters

Scientific data are often grids, matrices or fields. Storing them in one contiguous block (rather than as a vector of vectors) keeps the memory compact and cache-friendly; `mdspan` adds readable index syntax `x[r, c]` without any cost. Used in `ca-motif-fingerprinting` (`grid.hpp`) for all lattices.

## Minimal example

`mdspan.cpp` stores a 4096 × 4096 grid of doubles in a `std::vector` and creates two views on the same memory: `x`, row-major, and `y`, column-major. `x[1, 2]` and `y[2, 1]` are the same element. It then sums the grid three ways:

1. with the view, rows in the outer loop (walks through memory in order),
2. with manual indexing `cells[r * cols + c]` (the same order),
3. with the view, columns in the outer loop (jumps by one row length at each step).

Each sum is repeated seven times and the median time is reported.

## Measured

Expected: 1 and 2 equally fast, since the compiler turns `x[r, c]` into the same multiplication and addition; 3 several times slower, because every access jumps 32 kB through memory and misses the cache.

Example output (cloud Linux VM, Clang 18 with libc++):

```
view size in bytes: 24 (pointer and two extents), data: 128 MB
x[1, 2] = 3 is cells[1 * cols + 2] = 3
column-major y[2, 1] = 3 is the same element
sum, mdspan, rows first:    50331645 in   18.62 ms
sum, manual index:          50331645 in   18.42 ms
sum, mdspan, columns first: 50331645 in  189.44 ms (10.2 times slower)
```

## Pitfalls

- No bounds checking: `x[r, c]` outside the extents is undefined behaviour.
- No wrap-around: periodic boundaries (a torus) need their own index functions.
- The view does not keep the data alive: if the vector is destroyed or resized, the view dangles.
- Mixing up `layout_right` and `layout_left` silently transposes the data.

## Compiler support

Apple clang from Xcode 16, Clang with libc++ (version 17 or later), GCC 15 or later. Not GCC 14 or earlier. On Ubuntu 24.04: install `clang`, `libc++-18-dev`, `libc++abi-18-dev` and build with `make CXX=clang++ STDLIB=-stdlib=libc++`.

## Exercises

1. Write a function `periodic(x, r, c)` that reads a cell with wrap-around indices on a torus.
2. Create a three-dimensional view on the same vector, for example 16 × 1024 × 1024, and sum it.
3. Replace `std::dextents` by fixed extents `std::extents<std::size_t, 4096, 4096>` and compare the speed.

## References

- cppreference: https://en.cppreference.com/w/cpp/container/mdspan
- Proposal P0009, "MDSPAN": https://wg21.link/p0009

## See also

[span](../span/), [aos-soa](../aos-soa/), [cache-hierarchy](../cache-hierarchy/)
