// Formatted output with std::format and std::print (C++20 and C++23).
//
// Type-safe, Python-like format strings: "{}" for a value, "{:8.3f}" for
// width and precision. The format string is checked at compile time: a wrong
// number of arguments or a format that does not fit the type is a compile
// error, unlike printf. The program shows the common formats, writes a small
// CSV file, and compares the speed of writing numbers with std::print,
// printf and iostream.

#include <chrono>
#include <cstdio>
#include <format>
#include <fstream>
#include <print>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;

int main() {
    const double pi = 3.14159265358979;
    const int n = 42;
    std::println("default:           {} {}", pi, n);
    std::println("precision:         {:.3f} {:.2e}", pi, pi * 1e6);
    std::println("width, alignment:  [{:>8}] [{:<8}] [{:^8}]", n, n, n);
    std::println("zero padding:      {:06d}", n);
    std::println("hexadecimal:       {:#x}, binary: {:#b}", 255, 10);
    std::println("argument order:    {1} before {0}", "first", "second");
    const std::string s = std::format("run_L{}_seed{:03}.csv", 256, 7);   // build a string
    std::println("file name:         {}", s);

    // A CSV file, one row per record.
    {
        std::ofstream out("example.csv");
        std::println(out, "step,temperature,magnetisation");
        for (int step = 0; step < 3; ++step) std::println(out, "{},{:.4f},{:.6f}", step, 2.0 + 0.1 * step, 0.9 - 0.2 * step);
    }
    std::println("wrote example.csv");

    // Speed: one million numbers written to a file with each method.
    const int rows = 1'000'000;
    auto time_ms = [](auto f) {
        const auto t0 = Clock::now();
        f();
        return std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
    };
    const double t_print = time_ms([&] {
        std::FILE* f = std::fopen("bench.csv", "w");
        for (int i = 0; i < rows; ++i) std::println(f, "{},{:.6f}", i, i * 1e-3);
        std::fclose(f);
    });
    const double t_printf = time_ms([&] {
        std::FILE* f = std::fopen("bench.csv", "w");
        for (int i = 0; i < rows; ++i) std::fprintf(f, "%d,%.6f\n", i, i * 1e-3);
        std::fclose(f);
    });
    const double t_stream = time_ms([&] {
        std::ofstream f("bench.csv");
        f.setf(std::ios::fixed);
        f.precision(6);
        for (int i = 0; i < rows; ++i) f << i << ',' << i * 1e-3 << '\n';
    });
    std::remove("bench.csv");
    std::println("1e6 rows: std::println {:.0f} ms, fprintf {:.0f} ms, ofstream {:.0f} ms", t_print, t_printf, t_stream);
}
