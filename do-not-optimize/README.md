# do-not-optimize

**Category:** Time measurement

**C++ entity:** an empty GCC/Clang inline assembler statement, `asm volatile("" : : "r,m"(value) : "memory")`, wrapped in a function template. Not part of the C++ standard; the same idea as `benchmark::DoNotOptimize` in Google Benchmark.

**Algorithm or method:** an optimisation barrier. The compiler must assume that the assembler statement reads `value` (and any memory), so it must compute `value` before it and cannot delete or move the computation; the statement itself emits no instructions.

**Complexity:** zero instructions at run time.

## Why it matters

Under the as-if rule, an optimising compiler may delete any computation without observable effect. A benchmark whose result is not used then measures an empty loop and reports impossible speeds. Printing the result at the end also works, but the barrier keeps the result "used" at the exact point you stop the clock.

## Minimal example

`do-not-optimize.cpp` times the same loop twice: once with its result discarded, once with the result passed to `do_not_optimize`. The loop length depends on `argc`, so the compiler cannot compute it at compile time.

## Measured

Expected: the discarded version takes (almost) no time, because the compiler removed the loop; the kept version takes as long as the work really does.

Example output (cloud Linux VM, Clang 18 with libc++, `-O3`):

```
result discarded:             0.000 ms  (the loop was removed)
result kept with barrier:   108.585 ms
(kept result 5323372528637611776)
```

## Pitfalls

- The barrier keeps the *result*; the compiler may still simplify the computation itself (for example replace a loop by a closed formula). Check the generated code if results look too good.
- It works with GCC and Clang only; MSVC needs a different construct.
- Do not leave barriers inside production code; they can block useful optimisations.

## Compiler support

GCC and Clang (including Apple clang).

## Exercises

1. Compile with `-O0` and compare the two times.
2. Replace the loop body by `s += i` and see whether the kept version still takes time; explain what the compiler did (hint: look at the assembly with `-S`).

## References

- Google Benchmark, "Preventing optimisation": https://github.com/google/benchmark/blob/main/docs/user_guide.md#preventing-optimization
- C. Carruth, "Tuning C++: Benchmarks, and CPUs, and Compilers! Oh My!", CppCon 2015.

## See also

[chrono-timing](../chrono-timing/), [optimisation-flags](../optimisation-flags/)
