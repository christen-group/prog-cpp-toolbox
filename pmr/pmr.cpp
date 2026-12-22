// Polymorphic memory resources (std::pmr): choosing where containers allocate.
//
// A std::pmr::monotonic_buffer_resource hands out memory from one large
// buffer by moving a pointer forward ("bump allocation") and never frees
// single blocks; everything is released at once when the resource is
// destroyed. For many short-lived small allocations, such as building a list
// or a map per time step, this is much faster than the general-purpose heap.

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <list>
#include <memory_resource>
#include <print>
#include <vector>

using Clock = std::chrono::steady_clock;

template <class F>
double median_ms(F f, int repeats) {
    std::vector<double> times;
    for (int i = 0; i < repeats; ++i) {
        const auto t0 = Clock::now();
        f();
        times.push_back(std::chrono::duration<double, std::milli>(Clock::now() - t0).count());
    }
    std::ranges::sort(times);
    return times[times.size() / 2];
}

int main() {
    const int n = 1'000'000;
    long check1 = 0, check2 = 0;

    // A linked list allocates one node per element.
    const double t_heap = median_ms([&] {
        std::list<int> l;
        for (int i = 0; i < n; ++i) l.push_back(i);
        check1 = l.back();
    }, 9);

    // One large block, allocated once and reused for every repetition, as a
    // simulation would reuse it in every time step.
    std::vector<std::byte> buffer(static_cast<std::size_t>(n) * 32);
    const double t_arena = median_ms([&] {
        std::pmr::monotonic_buffer_resource arena(buffer.data(), buffer.size());
        std::pmr::list<int> l(&arena);                               // allocates from the arena
        for (int i = 0; i < n; ++i) l.push_back(i);
        check2 = l.back();
    }, 9);

    std::println("std::list, 1e6 push_back, default heap:     {:7.2f} ms", t_heap);
    std::println("std::pmr::list, 1e6 push_back, arena:       {:7.2f} ms", t_arena);
    std::println("arena is {:.1f} times faster (check {} = {})", t_heap / t_arena, check1, check2);
}
