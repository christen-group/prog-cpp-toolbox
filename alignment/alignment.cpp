// Alignment and padding.
//
// Every type has an alignment: its address must be a multiple of it. The
// compiler inserts padding between struct members so that each member is
// aligned, and at the end so that arrays of the struct stay aligned. The
// order of the members therefore changes the size of a struct. alignas
// requests a larger alignment, for example to a 64-byte cache line.

#include <cstddef>
#include <cstdint>
#include <new>
#include <print>
#include <vector>

struct BadOrder {      // char, double, char: padding after each char
    char flag;
    double value;
    char kind;
};

struct GoodOrder {     // largest member first: padding only at the end
    double value;
    char flag;
    char kind;
};

struct alignas(64) CacheLineAligned {   // starts on a cache line, occupies one
    double value;
};

int main() {
    std::println("alignof(char) = {}, alignof(int) = {}, alignof(double) = {}",
                 alignof(char), alignof(int), alignof(double));

    std::println("BadOrder:  sizeof = {:2}, members at offsets {}, {}, {}",
                 sizeof(BadOrder), offsetof(BadOrder, flag), offsetof(BadOrder, value), offsetof(BadOrder, kind));
    std::println("GoodOrder: sizeof = {:2}, members at offsets {}, {}, {}",
                 sizeof(GoodOrder), offsetof(GoodOrder, value), offsetof(GoodOrder, flag), offsetof(GoodOrder, kind));
    std::println("one million records: {} MB versus {} MB",
                 sizeof(BadOrder) * 1'000'000 / 1'000'000, sizeof(GoodOrder) * 1'000'000 / 1'000'000);

    std::println("CacheLineAligned: sizeof = {}, alignof = {}", sizeof(CacheLineAligned), alignof(CacheLineAligned));
#ifdef __cpp_lib_hardware_interference_size
    std::println("std::hardware_destructive_interference_size = {} bytes",
                 std::hardware_destructive_interference_size);
#else
    std::println("std::hardware_destructive_interference_size: not provided by this standard library");
#endif

    // A vector of aligned structs: every element starts on a cache line.
    std::vector<CacheLineAligned> v(4);
    for (const auto& e : v)
        std::println("element at address ... {:#06x} (address mod 64 = {})",
                     reinterpret_cast<std::uintptr_t>(&e) & 0xffff, reinterpret_cast<std::uintptr_t>(&e) % 64);
}
