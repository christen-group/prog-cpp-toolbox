# auto-vectorisation

**Category:** Parallelism and vectorisation; Compiler and build

**C++ entity:** ordinary loops; compiler flags `-O3 -march=native`, `-fno-vectorize` (Clang) and `-fno-tree-vectorize` (GCC) to switch vectorisation off, and optimisation reports `-Rpass=loop-vectorize` (Clang) and `-fopt-info-vec` (GCC).

**Algorithm or method:** loop vectorisation, a compiler transformation. A loop is rewritten to process w elements per iteration with SIMD (single instruction, multiple data) instructions, where w is the vector width (for doubles: 2 with SSE2 and NEON, 4 with AVX2, 8 with AVX-512), plus a scalar remainder loop. Legal only if the result is unchanged: iterations must be independent (no loop-carried dependence), or a reduction whose operation may be reordered. Integer addition is associative; floating-point addition is not, because rounding depends on the order.

**Complexity:** the same O(n); ideally w times fewer instructions, in practice limited by memory bandwidth.

## Why it matters

Vector units are a large part of a modern core's arithmetic power. Code written so that the compiler can vectorise it (contiguous arrays, independent iterations, no hidden aliasing, see [aos-soa](../aos-soa/)) gets much of that for free. The compiler's report says which loops were vectorised and why others were not, a quicker route than guessing.

## Minimal example

`auto-vectorisation.cpp` times four loops on a million elements: axpy (y += a · x), an integer sum, a double sum and a prefix sum. `make compare` builds and runs a vectorised and a non-vectorised version; `make report` shows the compiler's reasons.

## Measured

Expected: axpy and the integer sum clearly faster when vectorised; the double sum and the prefix sum equally fast in both builds, because neither is vectorised.

Example output (cloud Linux VM, Clang 18 with libc++, `make compare`):

```
== vectorised
axpy:          0.603 ms
int sum:       0.174 ms
double sum:    0.644 ms
prefix sum:    0.787 ms
(checks: 3145728 1048576 12.000)
== not vectorised
axpy:          0.795 ms
int sum:       0.302 ms
double sum:    0.636 ms
prefix sum:    0.681 ms
(checks: 3145728 1048576 12.000)

$ make report   (excerpt)
auto-vectorisation.cpp:25:5: remark: vectorized loop (vectorization width: 4, interleaved count: 4) [-Rpass=loop-vectorize]
auto-vectorisation.cpp:30:5: remark: vectorized loop (vectorization width: 4, interleaved count: 4) [-Rpass=loop-vectorize]
auto-vectorisation.cpp:36:43: remark: loop not vectorized: cannot prove it is safe to reorder floating-point operations; allow reordering by specifying '#pragma clang loop vectorize(enable)' before the loop or by providing the compiler option '-ffast-math'. [-Rpass-analysis=loop-vectorize]
auto-vectorisation.cpp:41:46: remark: loop not vectorized: unsafe dependent memory operations in loop. Use #pragma clang loop distribute(enable) to allow loop distribution to attempt to isolate the offending operations into a separate loop
```

## Pitfalls

- `-ffast-math` lets the compiler vectorise the double sum but changes the result in the last digits, and also allows other unsafe transformations (see [floating-point](../floating-point/)). `-fassociative-math` is the narrower switch.
- If two pointer arguments might overlap (aliasing), the compiler either adds a run-time check or does not vectorise; `__restrict` promises no overlap.
- `-march=native` builds for the processor you compile on; the program may not run on an older one.

## Compiler support

GCC and Clang; the report flags differ, and the Makefile picks the right ones.

## Exercises

1. Run `make report` and find the compiler's reason for not vectorising the double sum.
2. Add `-fassociative-math -fno-signed-zeros` to `EXTRA`, rebuild, and compare speed and the printed double sum.

## References

- Clang, Auto-Vectorization in LLVM: https://llvm.org/docs/Vectorizers.html
- GCC, Auto-vectorization: https://gcc.gnu.org/projects/tree-ssa/vectorization.html

## See also

[aos-soa](../aos-soa/), [floating-point](../floating-point/), [optimisation-flags](../optimisation-flags/)
