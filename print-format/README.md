# print-format

**Category:** Compiler and build

**C++ entity:** function templates `std::format` (header `<format>`, C++20), `std::print` and `std::println` (header `<print>`, C++23); the format string type `std::format_string`, checked at compile time.

**Algorithm or method:** type-safe string formatting. A format string with replacement fields `{index:spec}` is parsed at compile time against the argument types; a mismatch is a compile error. At run time, each argument is converted by a formatter specialised for its type; floating-point numbers use the shortest representation that reads back exactly (by default) or the requested precision.

**Complexity:** linear in the length of the output.

## Why it matters

Simulations write a lot of numbers: CSV files of observables, log lines, file names with parameters. `printf` is fast but not type-safe (a wrong `%` code is undefined behaviour); `iostream` is type-safe but verbose and stateful (precision settings persist). `std::print` combines safety, a compact syntax and good speed, and is the modern default.

## Minimal example

`print-format.cpp` shows the common format specifications (precision, width and alignment, zero padding, hexadecimal and binary, argument order), builds a file name with `std::format`, writes a small CSV file, and times writing one million rows with `std::println`, `fprintf` and `std::ofstream`.

## Measured

Example output (cloud Linux VM, Clang 18 with libc++):

```
default:           3.14159265358979 42
precision:         3.142 3.14e+06
width, alignment:  [      42] [42      ] [   42   ]
zero padding:      000042
hexadecimal:       0xff, binary: 0b1010
argument order:    second before first
file name:         run_L256_seed007.csv
wrote example.csv
1e6 rows: std::println 273 ms, fprintf 336 ms, ofstream 426 ms
```

## Pitfalls

- `{}` prints a double in the shortest exact form (for example `3.14159265358979`), not with six decimals as `printf("%f")` does; give a precision for tables.
- The format string must be a compile-time constant; for run-time format strings use `std::vformat`.
- GCC 14 lacks formatting of ranges (printing a vector directly with `{}`); GCC 15, Clang with libc++ and Apple clang have it.

## Compiler support

`std::format`: GCC 13, Clang 17 with libc++, Apple clang (Xcode 15). `std::print`: GCC 14, Clang 18 with libc++, Apple clang.

## Exercises

1. Write a CSV row of a struct with a custom `std::formatter` specialisation.
2. Try `std::println("{:d}", 3.14)` and read the compile error.

## References

- cppreference: https://en.cppreference.com/w/cpp/io/print, https://en.cppreference.com/w/cpp/utility/format/spec
- V. Zverovich, {fmt} library, the basis of `std::format`: https://fmt.dev

## See also

[constexpr](../constexpr/), [random-across-libraries](../random-across-libraries/)
