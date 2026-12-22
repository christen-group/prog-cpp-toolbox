// One benchmark, built with different optimisation flags (see the Makefile).
//
// The benchmark is Conway's Game of Life on a 1024 x 1024 torus for 100
// steps: a typical cellular-automaton kernel with a 3 x 3 stencil and a
// data-dependent rule. Each build prints its run time and a checksum; the
// checksum must be the same for every build.

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <print>
#include <utility>
#include <vector>

using Clock = std::chrono::steady_clock;

struct Grid {
    std::size_t n;
    std::vector<std::uint8_t> cells;
};

void life_step(const Grid& now, Grid& next) {
    const std::size_t n = now.n;
    for (std::size_t r = 0; r < n; ++r) {
        const std::size_t up = (r == 0 ? n - 1 : r - 1) * n, mid = r * n, down = (r + 1 == n ? 0 : r + 1) * n;
        for (std::size_t c = 0; c < n; ++c) {
            const std::size_t left = c == 0 ? n - 1 : c - 1, right = c + 1 == n ? 0 : c + 1;
            const int alive = now.cells[up + left] + now.cells[up + c] + now.cells[up + right]
                            + now.cells[mid + left] + now.cells[mid + right]
                            + now.cells[down + left] + now.cells[down + c] + now.cells[down + right];
            const std::uint8_t self = now.cells[mid + c];
            next.cells[mid + c] = alive == 3 || (self && alive == 2);
        }
    }
}

int main() {
    const std::size_t n = 1024;
    Grid a{n, std::vector<std::uint8_t>(n * n)}, b = a;
    std::uint64_t state = 12345;                       // simple fixed random start
    for (auto& cell : a.cells) {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        cell = (state >> 60) < 5;                      // about 31 % alive
    }
    const auto t0 = Clock::now();
    for (int step = 0; step < 100; ++step) {
        life_step(a, b);
        std::swap(a, b);
    }
    const double ms = std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
    std::uint64_t alive = 0;
    for (auto cell : a.cells) alive += cell;
    std::println("{:8.1f} ms   live cells after 100 steps: {}", ms, alive);
}
