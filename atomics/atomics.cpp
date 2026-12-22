// The cost of sharing: one atomic counter versus per-thread accumulation.
//
// Four ways for several threads to count events (here: every number that is
// divisible by 3):
//   1. one shared std::atomic, fetch_add for every event
//   2. one shared counter protected by a std::mutex
//   3. each thread counts in a local variable and adds it to a shared
//      atomic once at the end
//   4. a plain shared int without protection: a data race, wrong results
// Version 3 is the pattern to use: correct and almost free.

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <mutex>
#include <print>
#include <thread>
#include <vector>

using Clock = std::chrono::steady_clock;

template <class Body>
double run_ms(unsigned threads, Body body) {
    const auto t0 = Clock::now();
    std::vector<std::thread> pool;
    for (unsigned t = 0; t < threads; ++t) pool.emplace_back(body, t);
    for (auto& th : pool) th.join();
    return std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
}

int main() {
    const unsigned threads = std::max(2u, std::min(8u, std::thread::hardware_concurrency()));
    const std::uint64_t n = 20'000'000;              // numbers per thread
    const std::uint64_t expected = threads * ((n + 2) / 3);
    std::println("threads: {}, numbers per thread: {}, expected count: {}", threads, n, expected);

    std::atomic<std::uint64_t> shared{0};
    const double t1 = run_ms(threads, [&](unsigned) {
        for (std::uint64_t i = 0; i < n; ++i)
            if (i % 3 == 0) shared.fetch_add(1, std::memory_order_relaxed);
    });
    std::println("1. shared atomic, every event:  {:8.1f} ms, count {}", t1, shared.load());

    std::mutex m;
    std::uint64_t locked = 0;
    const double t2 = run_ms(threads, [&](unsigned) {
        for (std::uint64_t i = 0; i < n; ++i)
            if (i % 3 == 0) { std::lock_guard lock(m); ++locked; }
    });
    std::println("2. shared counter with mutex:   {:8.1f} ms, count {}", t2, locked);

    std::atomic<std::uint64_t> combined{0};
    const double t3 = run_ms(threads, [&](unsigned) {
        std::uint64_t local = 0;
        for (std::uint64_t i = 0; i < n; ++i) local += (i % 3 == 0);
        combined.fetch_add(local, std::memory_order_relaxed);
    });
    std::println("3. local count, combined once:  {:8.1f} ms, count {}", t3, combined.load());

    volatile std::uint64_t racy = 0;                 // volatile keeps every increment, but is not atomic
    const double t4 = run_ms(threads, [&](unsigned) {
        for (std::uint64_t i = 0; i < n; ++i)
            if (i % 3 == 0) racy = racy + 1;         // data race: undefined behaviour
    });
    std::println("4. unprotected shared counter:  {:8.1f} ms, count {} (wrong: lost updates)", t4,
                 static_cast<std::uint64_t>(racy));
}
