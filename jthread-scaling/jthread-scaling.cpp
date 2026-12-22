// Parallel speedup with std::jthread, and Amdahl's law.
//
// A compute-bound workload (Monte Carlo estimate of pi, each thread with its
// own random generator) is split among 1, 2, 4, ... threads. A small part of
// the work is deliberately serial, as in real programs (setup, combining
// results, output). Amdahl's law predicts the speedup S(p) = 1 / (s + (1 - s) / p)
// for serial fraction s and p threads; the program compares it with the
// measured speedup.
// std::jthread (C++20) joins automatically when it goes out of scope.

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <print>
#include <random>
#include <thread>
#include <vector>

using Clock = std::chrono::steady_clock;

// Counts random points in the unit square that fall inside the quarter circle.
std::uint64_t hits(std::uint64_t samples, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::uniform_real_distribution<double> u(0.0, 1.0);
    std::uint64_t h = 0;
    for (std::uint64_t i = 0; i < samples; ++i) {
        const double x = u(rng), y = u(rng);
        h += x * x + y * y <= 1.0;
    }
    return h;
}

int main() {
    const std::uint64_t total = 100'000'000;
    const double serial_fraction = 0.05;
    const auto serial_samples = static_cast<std::uint64_t>(serial_fraction * total);
    const std::uint64_t parallel_samples = total - serial_samples;
    const unsigned hw = std::max(1u, std::thread::hardware_concurrency());

    std::println("hardware threads: {}, serial fraction of the work: {}", hw, serial_fraction);
    std::println("{:>8} {:>10} {:>9} {:>9} {:>10}", "threads", "time (s)", "speedup", "Amdahl", "pi");
    std::vector<unsigned> counts;                                  // 1, 2, 4, ... and hw itself
    for (unsigned p = 1; p < hw; p *= 2) counts.push_back(p);
    counts.push_back(hw);
    double t1 = 0.0;
    for (unsigned p : counts) {
        const auto t0 = Clock::now();
        std::uint64_t h = hits(serial_samples, 1);                 // serial part
        std::vector<std::uint64_t> partial(p, 0);
        {
            std::vector<std::jthread> pool;
            for (unsigned t = 0; t < p; ++t)
                pool.emplace_back([&partial, t, p, parallel_samples] {
                    partial[t] = hits(parallel_samples / p, 1000 + t);
                });
        }                                                          // jthreads join here
        for (auto v : partial) h += v;
        const double t = std::chrono::duration<double>(Clock::now() - t0).count();
        if (p == 1) t1 = t;
        const double amdahl = 1.0 / (serial_fraction + (1.0 - serial_fraction) / p);
        const double pi = 4.0 * static_cast<double>(h) / static_cast<double>(serial_samples + parallel_samples / p * p);
        std::println("{:>8} {:>10.3f} {:>9.2f} {:>9.2f} {:>10.6f}", p, t, t1 / t, amdahl, pi);
    }
}
