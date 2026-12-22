# span

**Category:** Data layout and views

**C++ entity:** class template `std::span<T, Extent>`, header `<span>`, C++20. A non-owning view, like [mdspan](../mdspan/) in one dimension.

**Data structure:** one-dimensional array view: a pointer to the first element and a length, referring to a contiguous sequence owned by someone else. With a fixed extent (`std::span<T, N>`), the length is part of the type and the view is just a pointer.

**Complexity:** element access, `size`, `first`, `last` and `subspan` all O(1); nothing is copied.

## Why it matters

Functions that work on arrays of numbers should not care whether the numbers live in a `std::vector`, a `std::array`, a C array or part of a larger buffer. A `std::span` parameter accepts all of them, without copying and without making the function a template. `std::span<const T>` also documents that the function only reads.

## Minimal example

`span.cpp` defines `sum(std::span<const double>)` and `scale(std::span<double>, double)`, then calls `sum` on a vector, an array and a C array, on parts of a vector (`first`, `last`, `subspan`), and uses `scale` to change the first two elements of the vector through a span.

## Measured

The size of a span: two words (pointer and length) for a dynamic extent, one word for a fixed extent.

Example output (cloud Linux VM, Clang 18 with libc++):

```
span size in bytes: 16 (pointer and length)
sum of vector:      36
sum of array:       100
sum of C array:     600
first 3:            6
last 2:             15
elements 2..5:      18
vector after scaling the first two elements by 10: [10, 20, 3, 4, 5, 6, 7, 8]
fixed-extent span: size 4, sizeof 8 (length is part of the type)
```

## Pitfalls

- A span does not keep the data alive: a span on a vector that is later resized or destroyed dangles.
- `std::span<double>` cannot be created from a `const` vector; use `std::span<const double>` for read-only functions.
- No bounds checking with `operator[]`.

## Compiler support

C++20: all current compilers. Printing a vector with `std::println` needs C++23.

## Exercises

1. Write `max_abs(std::span<const double>)` and call it on every row of a grid stored in one vector.
2. Split a vector into four spans of equal length and sum them separately.

## References

- cppreference: https://en.cppreference.com/w/cpp/container/span

## See also

[mdspan](../mdspan/), [aos-soa](../aos-soa/)
