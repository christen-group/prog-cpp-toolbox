// The cache hierarchy made visible.
//
// For working sets from 4 kB to 512 MB, the program follows a random cycle of
// pointers through the set (each load depends on the previous one, so the
// processor cannot overlap or prefetch them) and reports the average time per
// load. As the working set outgrows the L1, L2 and L3 caches, the time per
// load jumps: the steps in the curve are the cache sizes.

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <numeric>
#include <print>
#include <random>
#include <vector>

using Clock = std::chrono::steady_clock;

// Builds a random cyclic permutation: next[i] is the index visited after i.
// Each element is padded to a cache line (64 bytes), so every load touches a
// new line.
struct alignas(64) Node {
    std::size_t next;
};

double ns_per_load(std::size_t bytes, std::mt19937_64& rng) {
    const std::size_t n = std::max<std::size_t>(bytes / sizeof(Node), 2);
    std::vector<std::size_t> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::shuffle(order.begin() + 1, order.end(), rng);
    std::vector<Node> nodes(n);
    for (std::size_t i = 0; i < n; ++i) nodes[order[i]].next = order[(i + 1) % n];

    const std::size_t loads = 20'000'000;
    std::size_t p = 0;
    for (std::size_t i = 0; i < n; ++i) p = nodes[p].next;          // warm up: one full cycle
    const auto t0 = Clock::now();
    for (std::size_t i = 0; i < loads; ++i) p = nodes[p].next;
    const double ns = std::chrono::duration<double, std::nano>(Clock::now() - t0).count();
    asm volatile("" : : "r"(p));                                      // keep the chain
    return ns / static_cast<double>(loads);
}

int main() {
    std::mt19937_64 rng(1);
    std::println("{:>12}  {:>12}", "working set", "ns per load");
    for (std::size_t kb = 4; kb <= 512 * 1024; kb *= 2) {
        const double ns = ns_per_load(kb * 1024, rng);
        if (kb < 1024) std::println("{:>9} kB  {:12.2f}", kb, ns);
        else           std::println("{:>9} MB  {:12.2f}", kb / 1024, ns);
    }
}
