// Auto-vectorisation: which loops the compiler turns into SIMD code.
//
// SIMD instructions process several numbers at once (4 doubles with AVX2,
// 8 with AVX-512, 2 with ARM NEON). The compiler vectorises a loop by itself
// if it can prove that this gives the same result. Four loops:
//   axpy:        independent iterations                  -> vectorised
//   int sum:     reduction, integer addition is exact    -> vectorised
//   double sum:  reduction, but reordering floating-point additions changes
//                the rounding, which the compiler may not do -> not vectorised
//                (unless -ffast-math or -fassociative-math)
//   prefix sum:  each iteration needs the previous result -> not vectorised
// Build both versions and compare with `make compare`; see the compiler's
// reasons with `make report`.

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <print>
#include <vector>

using Clock = std::chrono::steady_clock;

void axpy(double a, const double* x, double* y, std::size_t n) {
    for (std::size_t i = 0; i < n; ++i) y[i] += a * x[i];
}

std::int64_t sum_int(const std::int32_t* x, std::size_t n) {
    std::int64_t s = 0;
    for (std::size_t i = 0; i < n; ++i) s += x[i];
    return s;
}

double sum_double(const double* x, std::size_t n) {
    double s = 0.0;
    for (std::size_t i = 0; i < n; ++i) s += x[i];
    return s;
}

void prefix_sum(double* x, std::size_t n) {
    for (std::size_t i = 1; i < n; ++i) x[i] += x[i - 1];
}

template <class F>
double best_ms(F f) {
    double best = 1e30;
    for (int r = 0; r < 20; ++r) {
        const auto t0 = Clock::now();
        asm volatile("" : : : "memory");
        f();
        asm volatile("" : : : "memory");
        best = std::min(best, std::chrono::duration<double, std::milli>(Clock::now() - t0).count());
    }
    return best;
}

int main() {
    const std::size_t n = 1 << 20;   // 1 M elements: 8 MB of doubles, mostly in cache
    std::vector<double> x(n, 1.0), y(n, 2.0), z(n, 1e-3);
    std::vector<std::int32_t> k(n, 3);
    double ds = 0.0;
    std::int64_t is = 0;

    std::println("axpy:        {:7.3f} ms", best_ms([&] { axpy(0.5, x.data(), y.data(), n); }));
    std::println("int sum:     {:7.3f} ms", best_ms([&] { is = sum_int(k.data(), n); }));
    std::println("double sum:  {:7.3f} ms", best_ms([&] { ds = sum_double(x.data(), n); }));
    std::println("prefix sum:  {:7.3f} ms", best_ms([&] { prefix_sum(z.data(), n); }));
    std::println("(checks: {} {} {:.3f})", is, ds, y[0]);
}
