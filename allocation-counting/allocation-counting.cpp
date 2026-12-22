// Counting heap allocations by replacing operator new and operator delete.
//
// The C++ standard allows a program to replace the global allocation
// functions. Our replacements count calls and bytes, then pass on to malloc
// and free. This shows how often common code allocates: a vector growing
// without reserve, a vector with reserve, short and long strings, and a
// std::map versus a sorted vector.

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdlib>
#include <map>
#include <new>
#include <print>
#include <string>
#include <vector>

namespace {
std::atomic<std::size_t> allocations{0}, bytes{0};
}

void* operator new(std::size_t size) {
    allocations.fetch_add(1, std::memory_order_relaxed);
    bytes.fetch_add(size, std::memory_order_relaxed);
    if (void* p = std::malloc(size == 0 ? 1 : size)) return p;
    throw std::bad_alloc();
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }

// Runs f and reports how many allocations and bytes it caused.
template <class F>
void count(const char* what, F f) {
    const std::size_t a0 = allocations.load(), b0 = bytes.load();
    f();
    std::println("{:<44} {:>8} allocations, {:>10} bytes", what, allocations.load() - a0, bytes.load() - b0);
}

int main() {
    const int n = 1'000'000;

    count("vector: push_back 1e6 ints, no reserve", [&] {
        std::vector<int> v;
        for (int i = 0; i < n; ++i) v.push_back(i);
    });
    count("vector: push_back 1e6 ints, after reserve", [&] {
        std::vector<int> v;
        v.reserve(n);
        for (int i = 0; i < n; ++i) v.push_back(i);
    });
    count("string of 10 characters", [] { std::string s(10, 'x'); (void)s; });
    count("string of 100 characters", [] { std::string s(100, 'x'); (void)s; });
    count("std::map<int, int>: 1e5 insertions", [] {
        std::map<int, int> m;
        for (int i = 0; i < 100'000; ++i) m[i] = i;
    });
    count("sorted vector of pairs: 1e5 elements", [] {
        std::vector<std::pair<int, int>> v;
        v.reserve(100'000);
        for (int i = 0; i < 100'000; ++i) v.emplace_back(i, i);
        std::ranges::sort(v);
    });
}
