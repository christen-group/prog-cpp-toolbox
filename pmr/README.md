# pmr

**Category:** Memory measurement

**C++ entity:** polymorphic memory resources, namespace `std::pmr`, header `<memory_resource>`, C++17: the abstract class `std::pmr::memory_resource`, concrete resources such as `monotonic_buffer_resource`, and container aliases such as `std::pmr::vector` and `std::pmr::list` that take a resource at construction.

**Data structure:** an arena (region, bump) allocator. It holds a buffer and a pointer to its first free byte; an allocation rounds the pointer up to the requested alignment, returns it and moves it forward by the requested size. Single blocks are never freed; the whole arena is released at once.

**Complexity:** allocation O(1) with a few instructions; deallocation of a single block is a no-op; releasing the arena O(1) (plus the cost of returning the buffer).

## Why it matters

Simulations often build temporary structures in every time step (neighbour lists, event queues, maps) and throw them away at the end. With the general-purpose heap, every node is a separate allocation and deallocation. An arena makes these nearly free and keeps the nodes close together in memory, which also helps the cache.

## Minimal example

`pmr.cpp` builds a linked list of a million integers twice: with `std::list` on the default heap, and with `std::pmr::list` allocating from a `monotonic_buffer_resource` on a buffer that is allocated once and reused, as a simulation would reuse it in every time step. Each is repeated nine times; the median is reported. Both timings include destroying the list.

## Measured

Expected: the arena version about twice as fast or more, because a million `malloc` and `free` calls are replaced by pointer increments; how much depends on the system allocator.

Example output (cloud Linux VM, Clang 18 with libc++):

```
std::list, 1e6 push_back, default heap:       16.45 ms
std::pmr::list, 1e6 push_back, arena:          8.99 ms
arena is 1.8 times faster (check 999999 = 999999)
```

## Pitfalls

- A monotonic resource only grows: memory freed by the container is not reused until the resource is destroyed. Not suitable for long-lived containers that shrink and grow.
- If the buffer is too small, the resource falls back to its upstream resource (by default the heap), silently.
- `std::pmr` containers are different types from the ordinary ones (`std::pmr::vector<int>` is not `std::vector<int>`).
- The resource must outlive every container that uses it.

## Compiler support

C++17. On macOS, Apple's libc++ needs macOS 14 or later at run time.

## Exercises

1. Make the buffer too small and observe that it still works (and how the speed changes).
2. Use `std::pmr::unsynchronized_pool_resource` instead and compare.

## References

- cppreference: https://en.cppreference.com/w/cpp/memory/monotonic_buffer_resource
- P. Halpern, "Allocators: The Good Parts", CppCon 2017.

## See also

[allocation-counting](../allocation-counting/), [peak-memory](../peak-memory/)
