# alignment

**Category:** Data layout and views

**C++ entity:** the `alignof` operator and the `alignas` specifier (C++11), `offsetof` (`<cstddef>`), `std::hardware_destructive_interference_size` (`<new>`, C++17).

**Data structure:** memory layout of records. Every type T has an alignment, a power of two; objects of T may only start at addresses that are multiples of it. A struct's members are laid out in declaration order; the compiler inserts *padding* bytes before a member to align it and after the last member so that the size is a multiple of the struct's alignment (otherwise the elements of an array would not all be aligned).

**Complexity:** none at run time; the layout is fixed at compile time.

## Why it matters

Padding wastes memory and bandwidth: with large arrays of records, ordering the members from largest to smallest alignment can save a third of the memory. Alignment to a 64-byte cache line is the cure for [false sharing](../false-sharing/) and helps vectorised loads.

## Minimal example

`alignment.cpp` prints the alignment of basic types, the size and member offsets of the same three members in two orders (`char, double, char` and `double, char, char`), and a struct with `alignas(64)`, whose elements in a vector all start at addresses divisible by 64.

## Measured

Sizes and offsets on this platform, and the cache-line size the standard library reports.

Example output (cloud Linux VM, Clang 18 with libc++):

```
alignof(char) = 1, alignof(int) = 4, alignof(double) = 8
BadOrder:  sizeof = 24, members at offsets 0, 8, 16
GoodOrder: sizeof = 16, members at offsets 0, 8, 9
one million records: 24 MB versus 16 MB
CacheLineAligned: sizeof = 64, alignof = 64
std::hardware_destructive_interference_size: not provided by this standard library
element at address ... 0x03c0 (address mod 64 = 0)
element at address ... 0x0400 (address mod 64 = 0)
element at address ... 0x0440 (address mod 64 = 0)
element at address ... 0x0480 (address mod 64 = 0)
```

## Pitfalls

- Sizes and alignments are platform-dependent; the values here are those of 64-bit Linux and macOS.
- `alignas` larger than the default new alignment (usually 16) needs C++17 aligned `new`, which `std::vector` uses automatically.
- `#pragma pack` removes padding but makes members misaligned, which is slow or illegal on some processors.

## Compiler support

All current compilers. `std::hardware_destructive_interference_size` is missing in some standard libraries; the program checks for it.

## Exercises

1. Predict the size of a struct with members `int, char, double, char, int`, then check.
2. Reorder `Particle` from [aos-soa](../aos-soa/) and check whether its size changes.

## References

- cppreference, objects and alignment: https://en.cppreference.com/w/cpp/language/object#Alignment

## See also

[aos-soa](../aos-soa/), [false-sharing](../false-sharing/)
