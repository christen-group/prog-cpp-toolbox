# optimisation-flags

**Category:** Compiler and build

**C++ entity:** compiler flags: optimisation levels `-O0` to `-O3`, `-march=native` (use every instruction set extension of the build machine), and profile-guided optimisation (PGO: `-fprofile-instr-generate` and `-fprofile-instr-use` in Clang, `-fprofile-generate` and `-fprofile-use` in GCC).

**Algorithm or method:** the same program compiled with increasing optimisation. `-O0` translates each statement literally; `-O1` and `-O2` add register allocation, inlining, common-subexpression elimination, loop optimisations; `-O3` adds more aggressive inlining and vectorisation; `-march=native` allows newer instructions (for example AVX2). PGO is a three-step method: build with instrumentation, run on representative input to record which branches are taken and which functions are hot, and rebuild using that profile to guide inlining, code layout and branch arrangement.

**Complexity:** the same algorithm in every build; only the generated code differs.

## Why it matters

The same source can differ in speed by an order of magnitude between `-O0` and `-O3`. Knowing what each step contributes avoids two mistakes: benchmarking a debug build, and expecting compiler flags to rescue a poor algorithm or data layout. PGO is little known but can add a few percent to tens of percent for branchy code, at the cost of a training run.

## Minimal example

`optimisation-flags.cpp` runs Conway's Game of Life on a 1024 × 1024 torus for 100 steps, a typical cellular-automaton kernel, and prints the run time and a checksum (live cells at the end). `make compare` builds six variants (`-O0`, `-O1`, `-O2`, `-O3`, `-O3 -march=native`, and PGO on top of that) and runs each.

## Measured

Expected: `-O0` several times slower than the others; beyond `-O2` the differences are small and can go either way, depending on whether the inner loop vectorises and on the processor; PGO a modest change, not necessarily an improvement. The checksum must be identical in every line. That higher optimisation is not automatically faster is itself the main lesson: measure.

Example output (cloud Linux VM, Clang 18 with libc++, `make compare`):

```
of-O0            1914.8 ms   live cells after 100 steps: 99323
of-O1             351.3 ms   live cells after 100 steps: 99323
of-O2             444.8 ms   live cells after 100 steps: 99323
of-O3             543.4 ms   live cells after 100 steps: 99323
of-O3-native      390.7 ms   live cells after 100 steps: 99323
of-pgo            391.6 ms   live cells after 100 steps: 99323
```

## Pitfalls

- A program built with `-march=native` may crash with "illegal instruction" on an older processor.
- `-O3` is not always faster than `-O2` (larger code, more pressure on the instruction cache); measure.
- PGO is only as good as the training run: a profile from an unrepresentative input can make things slower.
- Single runs vary; for real comparisons repeat each variant (see [chrono-timing](../chrono-timing/)).
- Link-time optimisation (`-flto`) matters for programs of several files; with one file, as here, it changes nothing.

## Compiler support

GCC and Clang; the Makefile chooses the PGO flags for the compiler. PGO with Clang needs `llvm-profdata` (on macOS `xcrun llvm-profdata`; on Ubuntu in the package `llvm-18`).

## Exercises

1. Look at the inner loop's assembly at `-O0` and `-O3` (`make of-O3` then rebuild with `-S`); find the vector instructions.
2. Replace the rule by a lookup table indexed by `self * 9 + alive`, and compare.

## References

- GCC, Optimize Options: https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html
- Clang, Profile Guided Optimization: https://clang.llvm.org/docs/UsersManual.html#profile-guided-optimization

## See also

[auto-vectorisation](../auto-vectorisation/), [do-not-optimize](../do-not-optimize/), [sanitizers](../sanitizers/)
