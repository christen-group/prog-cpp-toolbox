// Floating-point arithmetic is not real arithmetic.
//
// Every operation rounds to the nearest representable number, so addition is
// not associative: (a + b) + c can differ from a + (b + c). Consequences:
//   - the order of a summation changes the result,
//   - a long sum of small numbers loses accuracy,
//   - compensated (Kahan) summation recovers most of it,
//   - -ffast-math lets the compiler reorder operations, which can change
//     results and even remove the compensation in Kahan summation.
// The program sums the harmonic series 1 + 1/2 + ... + 1/n in single
// precision, in several ways, against a double-precision reference.

#include <cmath>
#include <print>
#include <vector>

float sum_forward(const std::vector<float>& x) {
    float s = 0.0f;
    for (float v : x) s += v;
    return s;
}

float sum_backward(const std::vector<float>& x) {
    float s = 0.0f;
    for (auto it = x.rbegin(); it != x.rend(); ++it) s += *it;
    return s;
}

// Kahan summation: c carries the rounding error of the previous addition.
float sum_kahan(const std::vector<float>& x) {
    float s = 0.0f, c = 0.0f;
    for (float v : x) {
        const float y = v - c;
        const float t = s + y;
        c = (t - s) - y;      // algebraically zero; in floating point, the lost low-order part
        s = t;
    }
    return s;
}

// Pairwise summation: sum halves recursively; error grows like log n, not n.
float sum_pairwise(const float* x, std::size_t n) {
    if (n <= 8) {
        float s = 0.0f;
        for (std::size_t i = 0; i < n; ++i) s += x[i];
        return s;
    }
    return sum_pairwise(x, n / 2) + sum_pairwise(x + n / 2, n - n / 2);
}

int main() {
    const double a = 0.1, b = 0.2, c = 0.3;
    std::println("0.1 + 0.2 == 0.3: {}   (0.1 + 0.2 = {:.17f})", a + b == c, a + b);
    const double big = 1e16;
    std::println("(1e16 + 1) - 1e16 = {},  (1e16 - 1e16) + 1 = {}", (big + 1.0) - big, (big - big) + 1.0);

    const std::size_t n = 10'000'000;
    std::vector<float> x(n);
    double reference = 0.0;
    for (std::size_t i = 0; i < n; ++i) x[i] = 1.0f / static_cast<float>(i + 1);
    for (std::size_t i = n; i-- > 0;) reference += static_cast<double>(x[i]);  // double, small first

    auto report = [&](const char* name, float s) {
        std::println("{:<28} {:.7f}   relative error {:.1e}", name, s, std::abs(s - reference) / reference);
    };
    std::println("harmonic sum of n = {} single-precision terms; reference (double): {:.7f}", n, reference);
    report("float, forward (large first)", sum_forward(x));
    report("float, backward (small first)", sum_backward(x));
    report("float, pairwise", sum_pairwise(x.data(), n));
    report("float, Kahan", sum_kahan(x));
}
