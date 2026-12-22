# branch-prediction

**Category:** Hardware performance

**C++ entity:** an ordinary `if` in a loop, kept as a conditional jump by an empty `asm volatile` statement in its body, and a branch-free version using a bit mask.

**Algorithm or method:** conditional summation over an array, with the branch outcome either unpredictable (random data) or predictable (sorted data), compared with a branch-free formulation: the condition is turned into a mask of all ones or all zeros (−1 or 0 as an integer) and combined with the value by bitwise AND, so no conditional jump is needed.

**Complexity:** O(n) in all cases; the difference lies in the pipeline flushes caused by mispredicted branches, each costing some 15–20 cycles.

## Why it matters

Stochastic simulations are full of data-dependent branches: `if (random < p)` in every cell of a Monte Carlo update is taken unpredictably by design. Knowing the cost of a mispredicted branch explains why such loops are slower than their arithmetic suggests, and when a branch-free formulation (or a lookup table) pays off.

## Minimal example

`branch-prediction.cpp` fills 50 million bytes with random values, makes a sorted copy, and sums all values ≥ 128 four ways: with a branch on random and on sorted data, and branch-free on both.

## Measured

Expected: with a branch, the random data several times slower than the sorted data; the branch-free version equally fast on both, at about the speed of the sorted case.

Example output (cloud Linux VM, Clang 18 with libc++):

```
with branch, random data:   242.08 ms
with branch, sorted data:    31.48 ms (7.7 times faster)
branch-free, random data:    33.09 ms
branch-free, sorted data:    33.70 ms
all sums equal: true
```

## Pitfalls

- Compilers often make such a simple loop branch-free themselves (a conditional move or vector instructions), and the difference disappears; Clang does so already at `-O1`. The empty `asm volatile("")` inside the branch prevents this, because it may only run when the condition holds. Remove it and compare.
- Timing a pure function repeatedly invites the compiler to compute it once, outside the timed section, and report 0 ms. The timing function therefore places optimisation barriers before and after the call (see [do-not-optimize](../do-not-optimize/)).
- Sorting to help the predictor costs O(n log n) and only pays when the data are used many times.

## Compiler support

Any C++ compiler; `std::println` needs C++23.

## Exercises

1. Remove the `asm volatile("")` line, rebuild and explain the result (look at the assembly with `-S`).
2. Replace the threshold 128 by 250, so that the branch is almost never taken; what happens with random data?

## References

- The classic question "Why is processing a sorted array faster than an unsorted array?", Stack Overflow, 2012.
- A. Fog, *The microarchitecture of Intel, AMD and VIA CPUs*, https://www.agner.org/optimize/

## See also

[perf-counters](../perf-counters/), [optimisation-flags](../optimisation-flags/)
