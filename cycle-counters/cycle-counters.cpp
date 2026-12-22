// Reading the processor's time-stamp counter.
//
// x86-64: rdtsc reads the time-stamp counter (TSC). On current processors it
// ticks at a constant rate (the nominal frequency), independent of turbo or
// power saving, so it is a fine-grained clock rather than a count of the
// cycles the core actually executed.
// ARM64 (Apple silicon, Linux on ARM): cntvct_el0 is the virtual counter of
// the generic timer, ticking at a fixed, much lower rate (cntfrq_el0, e.g.
// 24 MHz on Apple silicon).
// The program estimates the counter rate against steady_clock and the cost of
// one reading.

#include <chrono>
#include <cstdint>
#include <print>

#if defined(__x86_64__)
#include <x86intrin.h>
inline std::uint64_t read_counter() { return __rdtsc(); }
inline const char* counter_name() { return "rdtsc (x86-64 time-stamp counter)"; }
#elif defined(__aarch64__)
inline std::uint64_t read_counter() {
    std::uint64_t v;
    asm volatile("mrs %0, cntvct_el0" : "=r"(v));
    return v;
}
inline const char* counter_name() { return "cntvct_el0 (ARM64 virtual counter)"; }
#else
#error "this example supports x86-64 and ARM64"
#endif

using Clock = std::chrono::steady_clock;

int main() {
    std::println("counter: {}", counter_name());
#if defined(__aarch64__)
    std::uint64_t frequency;
    asm volatile("mrs %0, cntfrq_el0" : "=r"(frequency));
    std::println("counter frequency reported by the processor: {:.3f} MHz", frequency / 1e6);
#endif

    // Rate: count ticks during 200 ms of steady_clock time.
    const auto t0 = Clock::now();
    const std::uint64_t c0 = read_counter();
    while (Clock::now() - t0 < std::chrono::milliseconds(200)) {}
    const std::uint64_t c1 = read_counter();
    const double seconds = std::chrono::duration<double>(Clock::now() - t0).count();
    const double rate = static_cast<double>(c1 - c0) / seconds;
    std::println("measured counter rate: {:.1f} MHz", rate / 1e6);

    // Cost of one reading: many readings back to back.
    const int n = 10'000'000;
    const std::uint64_t a = read_counter();
    std::uint64_t sink = 0;
    for (int i = 0; i < n; ++i) sink += read_counter();
    const std::uint64_t b = read_counter();
    std::println("one reading takes about {:.1f} ticks = {:.1f} ns",
                 static_cast<double>(b - a) / n, static_cast<double>(b - a) / n / rate * 1e9);

    // Timing a short piece of code in ticks.
    volatile double x = 1.0;
    const std::uint64_t s = read_counter();
    for (int i = 0; i < 1000; ++i) x = x * 1.0000001;
    const std::uint64_t e = read_counter();
    std::println("1000 dependent multiplications: {} ticks = {:.0f} ns (sink {})", e - s,
                 static_cast<double>(e - s) / rate * 1e9, sink % 10);
}
