# aos-soa

**Category:** Data layout and views

**C++ entity:** plain `struct`s and `std::vector`; no library facility. A design pattern of data-oriented programming.

**Data structure:** two layouts of a table of records. *Array of structs* (AoS): an array whose elements are records, the fields of one record adjacent in memory. *Struct of arrays* (SoA): one array per field, so the values of one field for all records are adjacent. Both hold the same data; they differ in which values are neighbours in memory.

**Complexity:** the same number of operations; the memory traffic differs. A loop over k of f fields reads all f fields per record in AoS (memory moves in whole cache lines) but only the k needed arrays in SoA.

## Why it matters

Memory bandwidth, not arithmetic, limits most simulations. Choosing the layout by how the data are *used* (which fields each loop touches) rather than by what belongs together conceptually is the core of data-oriented design. SoA also lets the compiler vectorise loops with plain contiguous loads (see [auto-vectorisation](../auto-vectorisation/)).

## Minimal example

`aos-soa.cpp` stores ten million particles with eight double fields (64 bytes each) in both layouts and updates the positions, `x += vx * dt`, which uses only two of the eight fields.

## Measured

Expected: SoA several times faster, roughly the ratio of bytes read (64 versus 16 per particle) when memory bandwidth is the limit.

Example output (cloud Linux VM, Clang 18 with libc++):

```
particles: 10000000, bytes per particle: 64, data: 610 MB in either layout
update x += vx dt, AoS:   55.01 ms (reads all 64 bytes per particle)
update x += vx dt, SoA:    9.53 ms (reads 16 bytes per particle)
SoA is 5.8 times faster; check: 0.09 = 0.09
```

## Pitfalls

- SoA is not always better: a loop that uses all fields of each record reads the same data in both layouts, and AoS keeps them in one cache line.
- Keeping several SoA arrays the same length is the programmer's job.
- A mixed layout (arrays of small structs of the fields used together, "AoSoA") is often best in practice.

## Compiler support

Any C++ compiler; `std::println` needs C++23.

## Exercises

1. Add a loop that updates all three positions from all three velocities, and compare again.
2. Reorder the fields of `Particle` so that x and vx are adjacent, and see whether AoS improves.

## References

- R. Fabian, *Data-Oriented Design*, 2018, https://www.dataorienteddesign.com/dodbook/
- M. Acton, "Data-Oriented Design and C++", CppCon 2014.

## See also

[alignment](../alignment/), [memory-bandwidth](../memory-bandwidth/), [auto-vectorisation](../auto-vectorisation/)
