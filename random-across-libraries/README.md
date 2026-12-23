# random-across-libraries

**Category:** Reproducibility and correctness

**C++ entity:** random-number engines and distributions, header `<random>`, C++11: the engine `std::mt19937_64`, and the distributions `uniform_real_distribution`, `uniform_int_distribution`, `normal_distribution` and `bernoulli_distribution`.

**Algorithm or method:** an *engine* is a deterministic pseudo-random generator: a state and a transition function producing a sequence of integers. `mt19937_64` is the 64-bit Mersenne Twister (Matsumoto and Nishimura), whose algorithm and output the C++ standard specifies exactly. A *distribution* is an algorithm that turns engine output into numbers with a given distribution, for example by scaling, rejection sampling or the Box–Muller or Marsaglia polar method. The standard specifies only the resulting distribution, not the algorithm, so each standard library chooses its own.

**Complexity:** O(1) per number for all of these (amortised for rejection methods).

## Why it matters

A stochastic simulation is reproducible only if the same seed gives the same random numbers. With the same engine and seed, but different standard libraries (GCC's libstdc++ on Linux, libc++ with Clang and on macOS, MSVC on Windows), the distributions can turn identical engine output into different numbers. The same program with the same seed then gives different trajectories on different systems, which is correct behaviour by the standard, but surprising. Comparing the output of a program before and after a code change therefore needs the same standard library, or random-number code that does not depend on it.

## Minimal example

`random-across-libraries.cpp` checks the value the standard prescribes for the 10,000th output of a default-seeded `mt19937_64`, prints raw engine output for seed 42, then the first values of four distributions, each from a fresh engine with seed 42, and of a portable uniform distribution built directly from the engine's bits: `(rng() >> 11) * 2^-53`, which is the same everywhere.

## Measured

The same program, built with Clang and libc++ (as on macOS) and with GCC and libstdc++ (as on Linux), on the same machine:

```
standard library: libc++ 180100
10000th value, default seed: 9981545732273789042 (standard: 9981545732273789042)
engine, seed 42, raw:        13930160852258120406 11788048577503494824 13874630024467741450
uniform_real_distribution:   0.75515553295453897 0.63903139385469743
portable uniform from bits:  0.75515553295453897 0.63903139385469743
uniform_int_distribution:    1 3 6 5 1 1
normal_distribution:         1.293820 0.704988 0.397977
bernoulli_distribution:      0 0 0 1 0 1 0 1
```

```
standard library: libstdc++ 20240908
10000th value, default seed: 9981545732273789042 (standard: 9981545732273789042)
engine, seed 42, raw:        13930160852258120406 11788048577503494824 13874630024467741450
uniform_real_distribution:   0.75515553295453897 0.63903139385469743
portable uniform from bits:  0.75515553295453897 0.63903139385469743
uniform_int_distribution:    5 4 5 1 6 1
normal_distribution:         0.704988 1.293820 -0.574095
bernoulli_distribution:      0 0 0 1 0 1 0 1
```

The engine output is identical, as the standard requires. `uniform_real_distribution`, `bernoulli_distribution` and the portable uniform agree for these two libraries; `uniform_int_distribution` and `normal_distribution` differ. Nothing in the standard guarantees that even the agreeing ones stay equal in other versions or libraries.

## Pitfalls

- The order in which function arguments are evaluated is unspecified: `std::println("{} {}", rng(), rng())` prints the two numbers in a different order with GCC (right to left) than with Clang (left to right). Draw into variables first, as the program does. This mistake appeared while writing this entry.
- For reproducibility across systems, use only the engine and write the transformations yourself, or use a library with specified algorithms.
- `std::random_device` may be deterministic on some platforms; do not rely on it for seeding reproducible runs anyway; use explicit seeds.
- Seeding many parallel streams with consecutive seeds is common but not provably independent; counter-based generators (Philox, Threefry) are designed for that.

## Compiler support

C++11; `std::print` and `std::println` need C++23.

## Exercises

1. Write a portable `uniform_int(rng, a, b)` using rejection sampling on the engine's bits, and check that it gives the same numbers with both libraries.
2. Write a portable normal distribution with the Box–Muller method from the portable uniform.

## References

- cppreference: https://en.cppreference.com/w/cpp/numeric/random
- M. Matsumoto and T. Nishimura, "Mersenne Twister: a 623-dimensionally equidistributed uniform pseudo-random number generator", ACM TOMACS 8, 3–30, 1998.
- J. K. Salmon et al., "Parallel random numbers: as easy as 1, 2, 3", SC '11, 2011 (counter-based generators).

## See also

[floating-point](../floating-point/), [jthread-scaling](../jthread-scaling/)
