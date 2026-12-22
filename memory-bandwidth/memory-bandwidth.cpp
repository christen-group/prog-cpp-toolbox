// Memory bandwidth: the STREAM triad a[i] = b[i] + s * c[i].
//
// Three arrays far larger than the caches. Each element of the triad reads
// two doubles and writes one: 24 bytes of memory traffic for two floating-
// point operations, so the speed is set by memory bandwidth, not arithmetic.
// The program runs the triad on one thread and on all hardware threads,
// each thread working on its own contiguous part of the arrays.

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <print>
#include <thread>
#include <vector>

using Clock = std::chrono::steady_clock;

void triad(double* a, const double* b, const double* c, double s, std::size_t begin, std::size_t end) {
    for (std::size_t i = begin; i < end; ++i) a[i] = b[i] + s * c[i];
}

// Best time of `repeats` runs of the triad with `threads` threads, in seconds.
double best_seconds(std::vector<double>& a, const std::vector<double>& b, const std::vector<double>& c,
                    unsigned threads, int repeats) {
    const std::size_t n = a.size();
    double best = 1e30;
    for (int r = 0; r < repeats; ++r) {
        const auto t0 = Clock::now();
        std::vector<std::thread> pool;
        for (unsigned t = 0; t < threads; ++t) {
            const std::size_t begin = n * t / threads, end = n * (t + 1) / threads;
            pool.emplace_back(triad, a.data(), b.data(), c.data(), 3.0, begin, end);
        }
        for (auto& th : pool) th.join();
        best = std::min(best, std::chrono::duration<double>(Clock::now() - t0).count());
    }
    return best;
}

int main() {
    const std::size_t n = 40'000'000;   // 3 arrays of 320 MB
    std::vector<double> a(n, 0.0), b(n, 1.0), c(n, 2.0);
    const double bytes = 3.0 * sizeof(double) * static_cast<double>(n);
    const unsigned hw = std::max(1u, std::thread::hardware_concurrency());

    std::println("arrays: 3 x {} MB, hardware threads: {}", n * sizeof(double) / 1000000, hw);
    for (unsigned threads : {1u, hw}) {
        const double s = best_seconds(a, b, c, threads, 10);
        std::println("triad, {:3} thread(s): {:7.1f} GB/s", threads, bytes / s / 1e9);
    }
    std::println("(check a[0] = {})", a[0]);
}
