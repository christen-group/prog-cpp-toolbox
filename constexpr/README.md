# constexpr

**Category:** Compiler and build

**C++ entity:** the specifiers `constexpr` (C++11, much extended in C++14 and C++20) and `consteval` (C++20), and the declaration `static_assert`.

**Algorithm or method:** compile-time evaluation. A `constexpr` function is evaluated by the compiler when it is called in a context that requires a constant (a `constexpr` variable, an array size, a template argument, `static_assert`) and all its arguments are constants; otherwise it compiles to ordinary code. A `consteval` function ("immediate function") must always be evaluated at compile time. The result is stored in the program as data. A `static_assert` evaluates a condition during compilation and stops the build if it is false.

**Complexity:** zero at run time for compile-time results; the cost moves to compilation, which has limits on steps and recursion depth.

## Why it matters

Lookup tables (transition probabilities, neighbourhood counts, codes of local configurations), physical constants and derived parameters can be computed once by the compiler instead of at every program start, and checked by `static_assert` before the program ever runs. It also documents intent: a `constexpr` table cannot be changed by mistake.

## Minimal example

`constexpr.cpp` defines a binomial coefficient as a `constexpr` function and a table of bit counts for all 512 binary 3×3 neighbourhoods as a `consteval` function. Both are checked with `static_assert`. At run time it prints a binomial computed by the compiler and the same computed at run time, and counts how many neighbourhoods have k live cells, which equals the binomial coefficient C(9, k).

## Measured

What is computed when: the compile-time value is stored as a number in the program (check with `-S` and look for 137846528820). The histogram equals C(9, k) for each k.

Example output (cloud Linux VM, Clang 18 with libc++):

```
binomial(40, 20) at compile time: 137846528820
binomial(40, 20) at run time:     137846528820
neighbourhoods with 0 live cells:   1   (binomial(9, 0) = 1)
neighbourhoods with 1 live cells:   9   (binomial(9, 1) = 9)
neighbourhoods with 2 live cells:  36   (binomial(9, 2) = 36)
neighbourhoods with 3 live cells:  84   (binomial(9, 3) = 84)
neighbourhoods with 4 live cells: 126   (binomial(9, 4) = 126)
neighbourhoods with 5 live cells: 126   (binomial(9, 5) = 126)
neighbourhoods with 6 live cells:  84   (binomial(9, 6) = 84)
neighbourhoods with 7 live cells:  36   (binomial(9, 7) = 36)
neighbourhoods with 8 live cells:   9   (binomial(9, 8) = 9)
neighbourhoods with 9 live cells:   1   (binomial(9, 9) = 1)
```

## Pitfalls

- `constexpr` on a function only *allows* compile-time evaluation; the call is evaluated at compile time only where a constant is required. Use `consteval` or assign to a `constexpr` variable to force it.
- Most of `<cmath>` (such as `std::exp`) is not `constexpr` before C++26, so tables of transcendental functions still need run-time initialisation or a hand-written series.
- Undefined behaviour (overflow, out-of-bounds) during constant evaluation is a compile error, a useful check in itself.

## Compiler support

`consteval` needs C++20; `std::println` needs C++23.

## Exercises

1. Print `binomial(70, 35)`; the result is wrong. Why? (Hint: the intermediate product `r * (n − k + i)` exceeds 2⁶⁴, and unsigned arithmetic wraps around silently.) Change `std::uint64_t` to `std::int64_t` and make it a `constexpr` variable: now the compiler refuses, because signed overflow is undefined behaviour.
2. Build the powers 2⁰, 2¹, …, 2¹⁵ as a `constexpr` array and check one with `static_assert`.

## References

- cppreference: https://en.cppreference.com/w/cpp/language/constexpr, https://en.cppreference.com/w/cpp/language/consteval

## See also

[optimisation-flags](../optimisation-flags/), [print-format](../print-format/)
