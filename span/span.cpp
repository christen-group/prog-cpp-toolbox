// std::span: a one-dimensional view on contiguous data.
//
// A function that takes std::span<const double> accepts a std::vector, a
// std::array, a C array or a part of any of them, without copying and without
// templates. The program shows these uses and that a span is just a pointer
// and a length.

#include <array>
#include <cstddef>
#include <numeric>
#include <print>
#include <span>
#include <vector>

// Reads only: span of const.
double sum(std::span<const double> values) {
    return std::accumulate(values.begin(), values.end(), 0.0);
}

// Writes: span of non-const.
void scale(std::span<double> values, double factor) {
    for (double& v : values) v *= factor;
}

int main() {
    std::vector<double> v = {1, 2, 3, 4, 5, 6, 7, 8};
    std::array<double, 4> a = {10, 20, 30, 40};
    double c[3] = {100, 200, 300};

    std::println("span size in bytes: {} (pointer and length)", sizeof(std::span<const double>));
    std::println("sum of vector:      {}", sum(v));
    std::println("sum of array:       {}", sum(a));
    std::println("sum of C array:     {}", sum(c));

    // Parts of the data, without copying: first, last, subspan.
    const std::span<const double> all(v);
    std::println("first 3:            {}", sum(all.first(3)));
    std::println("last 2:             {}", sum(all.last(2)));
    std::println("elements 2..5:      {}", sum(all.subspan(2, 4)));

    // Writing through a span changes the original vector.
    scale(std::span(v).subspan(0, 2), 10.0);
    std::println("vector after scaling the first two elements by 10: {}", v);

    // A span with a fixed length known at compile time.
    std::span<double, 4> fixed(a);
    std::println("fixed-extent span: size {}, sizeof {} (length is part of the type)", fixed.size(), sizeof(fixed));
}
