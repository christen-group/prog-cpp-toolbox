// Random numbers: what is the same on every system, and what is not.
//
// The C++ standard fixes the engines exactly: std::mt19937_64 with a given
// seed produces the same sequence everywhere (the standard even states that
// its 10000th value with the default seed is 9981545732273789042).
// The distributions are NOT fixed: uniform_real_distribution, normal_distribution,
// uniform_int_distribution and the others may turn the same engine output into
// different numbers in libstdc++ (GCC), libc++ (Clang, Apple) and MSVC.
// So a simulation that uses distributions gives different results with
// different standard libraries, even with the same seed. Building a uniform
// double directly from the engine's bits avoids this.

#include <cstdint>
#include <print>
#include <random>

// A uniform double in [0, 1) from the top 53 bits of a 64-bit engine output:
// the same on every system.
double portable_uniform(std::mt19937_64& rng) { return static_cast<double>(rng() >> 11) * 0x1.0p-53; }

int main() {
#if defined(_LIBCPP_VERSION)
    std::println("standard library: libc++ {}", _LIBCPP_VERSION);
#elif defined(__GLIBCXX__)
    std::println("standard library: libstdc++ {}", __GLIBCXX__);
#else
    std::println("standard library: other");
#endif

    std::mt19937_64 check;                                        // default seed 5489
    for (int i = 1; i < 10000; ++i) check();
    std::println("10000th value, default seed: {} (standard: 9981545732273789042)", check());

    // Draw into variables one by one: the order in which function arguments
    // are evaluated is unspecified, so println(.., a(), a(), a()) would
    // itself differ between compilers (GCC right to left, Clang left to right).
    std::mt19937_64 a(42);
    const auto a1 = a(), a2 = a(), a3 = a();     // initialisers: evaluated left to right
    std::println("engine, seed 42, raw:        {} {} {}", a1, a2, a3);

    std::mt19937_64 b(42);
    std::uniform_real_distribution<double> u(0.0, 1.0);
    const double u1 = u(b), u2 = u(b);
    std::println("uniform_real_distribution:   {:.17f} {:.17f}", u1, u2);

    std::mt19937_64 c(42);
    const double p1 = portable_uniform(c), p2 = portable_uniform(c);
    std::println("portable uniform from bits:  {:.17f} {:.17f}", p1, p2);

    std::mt19937_64 d(42);
    std::uniform_int_distribution<int> die(1, 6);
    int dice[6];
    for (int& x : dice) x = die(d);
    std::print("uniform_int_distribution:   ");
    for (int x : dice) std::print(" {}", x);
    std::println("");

    std::mt19937_64 e(42);
    std::normal_distribution<double> gauss(0.0, 1.0);
    const double g1 = gauss(e), g2 = gauss(e), g3 = gauss(e);
    std::println("normal_distribution:         {:.6f} {:.6f} {:.6f}", g1, g2, g3);

    std::mt19937_64 f(42);
    std::bernoulli_distribution coin(0.5);
    int flips[8];
    for (int& x : flips) x = coin(f);
    std::print("bernoulli_distribution:     ");
    for (int x : flips) std::print(" {}", x);
    std::println("");
}
