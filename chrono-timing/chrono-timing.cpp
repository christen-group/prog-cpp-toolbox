// Measuring time with std::chrono.
//
// 1. Which clock: steady_clock never goes backwards; system_clock can jump
//    (time synchronisation, daylight saving); use steady_clock for durations.
// 2. Resolution: the smallest time step a clock actually shows.
// 3. Warm-up: the first run of a computation is often slower (memory is
//    touched for the first time, caches and branch predictors are cold).
// 4. Variation: repeated runs differ; report the median, not one run or the mean.

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <numeric>
#include <print>
#include <vector>

using Clock = std::chrono::steady_clock;

double ms_since(Clock::time_point t0) {
    return std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
}

int main() {
    std::println("steady_clock steady: {}, system_clock steady: {}, high_resolution_clock steady: {}",
                 std::chrono::steady_clock::is_steady, std::chrono::system_clock::is_steady,
                 std::chrono::high_resolution_clock::is_steady);

    // Resolution: smallest non-zero difference between two successive readings.
    auto smallest = Clock::duration::max();
    for (int i = 0; i < 100000; ++i) {
        const auto a = Clock::now();
        auto b = Clock::now();
        while (b == a) b = Clock::now();
        smallest = std::min(smallest, b - a);
    }
    std::println("steady_clock tick: {} ns nominal, smallest observed step: {} ns",
                 1e9 * Clock::period::num / Clock::period::den,
                 std::chrono::duration_cast<std::chrono::nanoseconds>(smallest).count());

    // The workload: allocate and sum 32 MB. The first run also pays for the
    // operating system mapping fresh memory pages.
    const std::size_t n = 4'000'000;
    std::vector<double> times;
    double result = 0.0;
    for (int run = 0; run < 31; ++run) {
        const auto t0 = Clock::now();
        std::vector<double> v(n, 1.0);
        result += std::accumulate(v.begin(), v.end(), 0.0);
        times.push_back(ms_since(t0));
    }
    std::println("first run: {:.3f} ms", times.front());
    std::vector<double> rest(times.begin() + 1, times.end());
    std::ranges::sort(rest);
    const double mean = std::accumulate(rest.begin(), rest.end(), 0.0) / static_cast<double>(rest.size());
    std::println("next 30 runs: min {:.3f}, median {:.3f}, mean {:.3f}, max {:.3f} ms",
                 rest.front(), rest[rest.size() / 2], mean, rest.back());
    std::println("(result {}, printed so that the work cannot be optimised away)", result);
}
