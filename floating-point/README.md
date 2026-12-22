# floating-point

**Category:** Reproducibility and correctness

**C++ entity:** the types `float` and `double` (IEEE 754 binary32 and binary64 on all current platforms) and the compiler flag `-ffast-math`.

**Algorithm or method:** summation of n floating-point numbers by four algorithms: forward (largest terms first), backward (smallest first), *pairwise* (recursively sum the two halves and add the results), and *Kahan compensated summation*, which keeps a running correction c = ((s + y) − s) − y holding the low-order bits lost in each addition. Each operation rounds to the nearest representable number (relative error at most u = 2⁻²⁴ for float, 2⁻⁵³ for double), which makes addition non-associative.

**Complexity:** all O(n); the error bound grows like n · u for naive summation, like log₂ n · u for pairwise summation, and is about 2u (independent of n) for Kahan summation.

## Why it matters

Simulations sum constantly: energies, magnetisations, averages over many samples. The order of summation changes the result, and with it the last digits of an observable, across compilers, optimisation levels and numbers of threads. It also means that a parallel sum (each thread sums part of the data) gives a slightly different result from the serial one. Knowing this keeps you from chasing a "bug" that is rounding, and tells you when a better summation is needed.

## Minimal example

`floating-point.cpp` shows that 0.1 + 0.2 ≠ 0.3 and that (1e16 + 1) − 1e16 ≠ (1e16 − 1e16) + 1, then sums the first ten million terms of the harmonic series in single precision, forward, backward, pairwise and with Kahan summation, against a double-precision reference. `make compare` also builds and runs the program with `-ffast-math`.

## Measured

Expected with standard settings: the forward sum the worst (once the sum is large, the small terms are lost), backward better, pairwise and Kahan close to the reference.

With `-ffast-math`, three things change at once, all visible in the example output. The compiler simplifies Kahan's correction, (t − s) − y, to zero, since it is zero in real arithmetic, so Kahan summation gives exactly the result of the naive forward sum. The forward sum itself becomes *more* accurate, because vectorisation splits it into several partial sums, a step towards pairwise summation. And the double-precision reference changes in its last digits. Faster and different, not simply faster.

Example output (cloud Linux VM, Clang 18 with libc++, `make compare`):

```
== standard
0.1 + 0.2 == 0.3: false   (0.1 + 0.2 = 0.30000000000000004)
(1e16 + 1) - 1e16 = 0,  (1e16 - 1e16) + 1 = 1
harmonic sum of n = 10000000 single-precision terms; reference (double): 16.6953114
float, forward (large first) 15.4036827   relative error 7.7e-02
float, backward (small first) 16.6860313   relative error 5.6e-04
float, pairwise              16.6953106   relative error 5.0e-08
float, Kahan                 16.6953106   relative error 5.0e-08
== -ffast-math
0.1 + 0.2 == 0.3: false   (0.1 + 0.2 = 0.30000000000000004)
(1e16 + 1) - 1e16 = 0,  (1e16 - 1e16) + 1 = 1
harmonic sum of n = 10000000 single-precision terms; reference (double): 16.6953108
float, forward (large first) 16.7072792   relative error 7.2e-04
float, backward (small first) 16.6951637   relative error 8.8e-06
float, pairwise              16.6953087   relative error 1.3e-07
float, Kahan                 16.7072792   relative error 7.2e-04
```

## Pitfalls

- `-ffast-math` allows reassociation, assumes there are no NaNs or infinities, and flushes very small numbers to zero; results change and NaN checks can stop working. `-O3` alone does not do this.
- Never compare floating-point results with `==`; compare with a tolerance suited to the computation.
- A parallel reduction changes the order of summation; results then depend on the number of threads.

## Compiler support

All compilers; `std::println` needs C++23.

## Exercises

1. Repeat the summations in `double` and compare the errors.
2. Sum the series in parallel with two threads (each half separately, then add the two results) and compare with the serial forward sum.

## References

- D. Goldberg, "What every computer scientist should know about floating-point arithmetic", ACM Computing Surveys 23, 5–48, 1991.
- N. J. Higham, *Accuracy and Stability of Numerical Algorithms*, 2nd edition, SIAM, 2002, chapter 4.
- W. Kahan, "Further remarks on reducing truncation errors", Communications of the ACM 8, 40, 1965.

## See also

[auto-vectorisation](../auto-vectorisation/), [random-across-libraries](../random-across-libraries/)
