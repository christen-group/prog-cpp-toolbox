// Keeping the compiler from deleting the work you want to time.
//
// With optimisation on, the compiler may remove a computation whose result is
// never used, or compute it at compile time. A benchmark of such code measures
// nothing. do_not_optimize(value) tells the compiler that the value is used
// (by an empty inline assembler statement it cannot see through), so the
// computation must happen, without adding any instructions of its own.

#include <chrono>
#include <cstdint>
#include <print>

using Clock = std::chrono::steady_clock;

// GCC and Clang: the value is an input to an (empty) assembler statement that
// may read memory, so it must be computed and must not be cached in a register.
template <class T>
inline void do_not_optimize(const T& value) {
    asm volatile("" : : "r,m"(value) : "memory");
}

std::uint64_t work(std::uint64_t n) {
    std::uint64_t s = 0;
    for (std::uint64_t i = 0; i < n; ++i) s += i * i ^ (i >> 3);
    return s;
}

double ms(Clock::time_point t0) { return std::chrono::duration<double, std::milli>(Clock::now() - t0).count(); }

int main(int argc, char**) {
    // n depends on argc so that it is not a compile-time constant.
    const std::uint64_t n = 200'000'000ULL + static_cast<std::uint64_t>(argc - 1);

    auto t0 = Clock::now();
    (void)work(n);                            // result discarded
    const double t_discarded = ms(t0);

    t0 = Clock::now();
    const std::uint64_t kept = work(n);
    do_not_optimize(kept);                    // result "used"
    const double t_kept = ms(t0);

    std::println("result discarded:          {:8.3f} ms  (the loop was removed)", t_discarded);
    std::println("result kept with barrier:  {:8.3f} ms", t_kept);
    std::println("(kept result {})", kept);
}
