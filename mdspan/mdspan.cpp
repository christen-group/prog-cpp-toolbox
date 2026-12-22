// std::mdspan: a multidimensional view on contiguous data.
//
// A grid of rows x cols numbers is stored in one std::vector, row by row.
// An mdspan view lets us write x[r, c] instead of cells[r * cols + c].
// The program checks that both give the same result at the same speed, and
// shows why the order of the loops matters: walking through memory in order
// (row by row) is much faster than jumping (column by column).

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <mdspan>
#include <print>
#include <vector>

using Clock = std::chrono::steady_clock;

// A view on a 2D grid of doubles, row-major (layout_right is the default).
using GridView = std::mdspan<const double, std::dextents<std::size_t, 2>>;
// The same data seen column-major, as in Fortran or Julia.
using ColumnMajorView = std::mdspan<const double, std::dextents<std::size_t, 2>, std::layout_left>;

double sum_view_rows_first(GridView x) {
    double s = 0.0;
    for (std::size_t r = 0; r < x.extent(0); ++r)
        for (std::size_t c = 0; c < x.extent(1); ++c) s += x[r, c];
    return s;
}

double sum_manual_index(const std::vector<double>& cells, std::size_t rows, std::size_t cols) {
    double s = 0.0;
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c) s += cells[r * cols + c];
    return s;
}

double sum_view_columns_first(GridView x) {
    double s = 0.0;
    for (std::size_t c = 0; c < x.extent(1); ++c)
        for (std::size_t r = 0; r < x.extent(0); ++r) s += x[r, c];
    return s;
}

// Median wall-clock time in milliseconds of `repeats` calls of f.
template <class F>
double median_ms(F f, int repeats, double& result) {
    std::vector<double> times;
    for (int i = 0; i < repeats; ++i) {
        const auto t0 = Clock::now();
        result = f();
        times.push_back(std::chrono::duration<double, std::milli>(Clock::now() - t0).count());
    }
    std::ranges::sort(times);
    return times[times.size() / 2];
}

int main() {
    const std::size_t rows = 4096, cols = 4096;
    std::vector<double> cells(rows * cols);
    for (std::size_t i = 0; i < cells.size(); ++i) cells[i] = static_cast<double>(i % 7);

    // A view: pointer plus extents. No data is copied.
    const GridView x(cells.data(), rows, cols);
    const ColumnMajorView y(cells.data(), cols, rows);  // same memory, other index order

    std::println("view size in bytes: {} (pointer and two extents), data: {} MB",
                 sizeof(x), cells.size() * sizeof(double) / (1024 * 1024));
    std::println("x[1, 2] = {} is cells[1 * cols + 2] = {}", x[1, 2], cells[1 * cols + 2]);
    std::println("column-major y[2, 1] = {} is the same element", y[2, 1]);

    double a = 0, b = 0, c = 0;
    const double t_view = median_ms([&] { return sum_view_rows_first(x); }, 7, a);
    const double t_manual = median_ms([&] { return sum_manual_index(cells, rows, cols); }, 7, b);
    const double t_columns = median_ms([&] { return sum_view_columns_first(x); }, 7, c);

    std::println("sum, mdspan, rows first:    {:.0f} in {:7.2f} ms", a, t_view);
    std::println("sum, manual index:          {:.0f} in {:7.2f} ms", b, t_manual);
    std::println("sum, mdspan, columns first: {:.0f} in {:7.2f} ms ({:.1f} times slower)", c, t_columns,
                 t_columns / t_view);
}
