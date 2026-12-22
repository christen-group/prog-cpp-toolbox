// Computing at compile time: constexpr and consteval.
//
// A constexpr function can run at compile time when its arguments are known
// then, and at run time otherwise. A consteval function must run at compile
// time. static_assert checks a condition during compilation. The program
// builds a lookup table at compile time (the heat-bath probabilities of the
// Ising model need exp, which is not constexpr before C++26, so the example
// uses a table of binomial coefficients and of bit counts instead) and shows
// that it costs nothing at run time.

#include <array>
#include <cstdint>
#include <print>

// Binomial coefficient by Pascal's rule: usable at compile time and at run time.
constexpr std::uint64_t binomial(unsigned n, unsigned k) {
    if (k > n) return 0;
    std::uint64_t r = 1;
    for (unsigned i = 1; i <= k; ++i) r = r * (n - k + i) / i;
    return r;
}

// Must run at compile time.
consteval std::array<std::uint8_t, 512> popcount_table() {
    std::array<std::uint8_t, 512> t{};
    for (unsigned i = 0; i < 512; ++i) {
        unsigned c = 0;
        for (unsigned b = i; b != 0; b >>= 1) c += b & 1u;
        t[i] = static_cast<std::uint8_t>(c);
    }
    return t;
}

// Built once, by the compiler; stored in the program as data.
constexpr auto kOnesIn9Bits = popcount_table();

// Checked during compilation: a wrong value stops the build.
static_assert(binomial(9, 3) == 84);
static_assert(kOnesIn9Bits[0b111000111] == 6);

int main(int argc, char**) {
    constexpr std::uint64_t at_compile_time = binomial(40, 20);   // computed by the compiler
    const std::uint64_t at_run_time = binomial(40 + static_cast<unsigned>(argc) - 1, 20);  // argc is unknown then
    std::println("binomial(40, 20) at compile time: {}", at_compile_time);
    std::println("binomial(40, 20) at run time:     {}", at_run_time);

    // How many of the 512 binary 3x3 neighbourhoods have exactly k live cells?
    std::array<int, 10> histogram{};
    for (auto ones : kOnesIn9Bits) ++histogram[ones];
    for (unsigned k = 0; k <= 9; ++k)
        std::println("neighbourhoods with {} live cells: {:3}   (binomial(9, {}) = {})", k, histogram[k], k, binomial(9, k));
}
