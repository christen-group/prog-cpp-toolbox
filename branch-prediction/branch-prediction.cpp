// Branch prediction: the same work on sorted and unsorted data.
//
// The loop adds up all values >= 128 in an array of random bytes. With
// random data, the branch "value >= 128" is taken half the time without
// pattern, and the processor's branch predictor guesses wrong about half the
// time; each wrong guess discards work in the pipeline (some 15-20 cycles).
// Sorted, the branch is false for the first half and true for the second,
// which the predictor learns at once. A branch-free version computes the
// same sum without a conditional jump and does not care about the order.
// Compilers often turn such a simple branch into branch-free code themselves;
// the empty asm statement inside the branch prevents that here, so that the
// branch stays a real conditional jump.

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <print>
#include <random>
#include <vector>

using Clock = std::chrono::steady_clock;

std::int64_t sum_branch(const std::vector<std::uint8_t>& v) {
    std::int64_t s = 0;
    for (auto x : v)
        if (x >= 128) {
            s += x;
            asm volatile("");   // must run only when the condition holds: keeps the jump
        }
    return s;
}

std::int64_t sum_branch_free(const std::vector<std::uint8_t>& v) {
    std::int64_t s = 0;
    for (auto x : v) {
        const std::int64_t mask = -static_cast<std::int64_t>(x >= 128);   // all ones or all zeros
        s += x & mask;
    }
    return s;
}

template <class F>
double best_ms(F f, std::int64_t& result) {
    double best = 1e30;
    for (int r = 0; r < 5; ++r) {
        const auto t0 = Clock::now();
        asm volatile("" : : : "memory");              // the data may have changed: compute anew
        result = f();
        asm volatile("" : : "r"(result) : "memory");  // the result is used here, before the clock stops
        best = std::min(best, std::chrono::duration<double, std::milli>(Clock::now() - t0).count());
    }
    return best;
}

int main() {
    std::vector<std::uint8_t> data(50'000'000);
    std::mt19937_64 rng(1);
    std::uniform_int_distribution<int> byte(0, 255);
    for (auto& x : data) x = static_cast<std::uint8_t>(byte(rng));
    std::vector<std::uint8_t> sorted = data;
    std::ranges::sort(sorted);

    std::int64_t r1, r2, r3, r4;
    const double t_random = best_ms([&] { return sum_branch(data); }, r1);
    const double t_sorted = best_ms([&] { return sum_branch(sorted); }, r2);
    const double t_free_random = best_ms([&] { return sum_branch_free(data); }, r3);
    const double t_free_sorted = best_ms([&] { return sum_branch_free(sorted); }, r4);

    std::println("with branch, random data:  {:7.2f} ms", t_random);
    std::println("with branch, sorted data:  {:7.2f} ms ({:.1f} times faster)", t_sorted, t_random / t_sorted);
    std::println("branch-free, random data:  {:7.2f} ms", t_free_random);
    std::println("branch-free, sorted data:  {:7.2f} ms", t_free_sorted);
    std::println("all sums equal: {}", r1 == r2 && r2 == r3 && r3 == r4);
}
