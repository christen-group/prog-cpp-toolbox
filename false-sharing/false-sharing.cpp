// False sharing: threads that do not share data still slow each other down.
//
// Each thread increments only its own counter. If the counters lie next to
// each other, they share one 64-byte cache line; every write by one core
// invalidates that line in the other cores' caches, and the line bounces
// between them. Padding each counter to its own cache line removes the
// contention, although the program's logic is unchanged.

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <print>
#include <thread>
#include <vector>

using Clock = std::chrono::steady_clock;

struct Packed {                 // 8 bytes: eight counters share a cache line
    std::atomic<long> value{0};
};

struct alignas(64) Padded {     // 64 bytes: one counter per cache line
    std::atomic<long> value{0};
};

template <class Counter>
double run_ms(unsigned threads, long increments) {
    std::vector<Counter> counters(threads);
    const auto t0 = Clock::now();
    std::vector<std::thread> pool;
    for (unsigned t = 0; t < threads; ++t)
        pool.emplace_back([&counters, t, increments] {
            for (long i = 0; i < increments; ++i) counters[t].value.fetch_add(1, std::memory_order_relaxed);
        });
    for (auto& th : pool) th.join();
    const double ms = std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
    long total = 0;
    for (auto& c : counters) total += c.value.load();
    if (total != static_cast<long>(threads) * increments) std::println("error: wrong total");
    return ms;
}

int main() {
    const unsigned threads = std::max(2u, std::min(8u, std::thread::hardware_concurrency()));
    const long increments = 50'000'000;
    std::println("threads: {}, increments per thread: {}", threads, increments);
    std::println("sizeof(Packed) = {}, sizeof(Padded) = {}", sizeof(Packed), sizeof(Padded));
    const double packed = run_ms<Packed>(threads, increments);
    const double padded = run_ms<Padded>(threads, increments);
    std::println("counters side by side (shared cache line): {:8.1f} ms", packed);
    std::println("counters padded to 64 bytes:               {:8.1f} ms ({:.1f} times faster)", padded, packed / padded);
}
