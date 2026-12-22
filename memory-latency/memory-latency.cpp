// Memory latency, and how the processor hides it.
//
// All loads go to a 256 MB array, far larger than any cache. What differs is
// the access pattern:
//   dependent, sequential: each load gives the next index, which is i + 1
//   dependent, random:     each load gives the next index, chosen at random
//   independent, random:   the random indices are known in advance
// Sequential access is fast because the hardware prefetcher fetches the next
// cache lines before they are needed. Dependent random loads expose the full
// latency of main memory. Independent random loads can be in flight at the
// same time (memory-level parallelism), so they cost much less per load.

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <numeric>
#include <print>
#include <random>
#include <vector>

using Clock = std::chrono::steady_clock;

template <class F>
double ns_per(std::size_t loads, F f) {
    const auto t0 = Clock::now();
    f();
    return std::chrono::duration<double, std::nano>(Clock::now() - t0).count() / static_cast<double>(loads);
}

int main() {
    const std::size_t n = 32 * 1024 * 1024;              // 32 M indices of 8 bytes = 256 MB
    const std::size_t loads = 20'000'000;
    std::mt19937_64 rng(1);

    // Sequential cycle: next[i] = i + 1.
    std::vector<std::size_t> next(n);
    for (std::size_t i = 0; i < n; ++i) next[i] = (i + 1) % n;
    std::size_t p = 0;
    const double seq = ns_per(loads, [&] { for (std::size_t i = 0; i < loads; ++i) p = next[p]; });
    asm volatile("" : : "r"(p));

    // Random cycle through all elements.
    std::vector<std::size_t> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::shuffle(order.begin() + 1, order.end(), rng);
    for (std::size_t i = 0; i < n; ++i) next[order[i]] = order[(i + 1) % n];
    p = 0;
    const double dep = ns_per(loads, [&] { for (std::size_t i = 0; i < loads; ++i) p = next[p]; });
    asm volatile("" : : "r"(p));

    // Independent random loads: the addresses do not depend on earlier loads.
    std::vector<std::size_t> idx(loads);
    std::uniform_int_distribution<std::size_t> pick(0, n - 1);
    for (auto& i : idx) i = pick(rng);
    std::size_t sum = 0;
    const double ind = ns_per(loads, [&] { for (std::size_t i = 0; i < loads; ++i) sum += next[idx[i]]; });
    asm volatile("" : : "r"(sum));

    std::println("array: {} MB", n * sizeof(std::size_t) / (1024 * 1024));
    std::println("dependent loads, sequential:   {:7.2f} ns per load (prefetcher hides latency)", seq);
    std::println("dependent loads, random:       {:7.2f} ns per load (full memory latency)", dep);
    std::println("independent loads, random:     {:7.2f} ns per load (several loads in flight)", ind);
    std::println("loads overlapping on average:  {:7.1f}", dep / ind);
}
