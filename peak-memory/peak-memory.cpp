// Memory use of a process: current resident memory and its peak.
//
// Resident memory (RSS) is the physical memory a process occupies. It grows
// when memory is first *touched*, not when it is allocated: the operating
// system maps pages lazily. The peak (maximum RSS) is what limits how large a
// simulation can run.
//   Peak:    getrusage(RUSAGE_SELF).ru_maxrss on Linux and macOS
//            (Linux: kilobytes, macOS: bytes).
//   Current: /proc/self/statm on Linux, task_info() on macOS.

#include <cstddef>
#include <cstdlib>
#include <print>
#include <sys/resource.h>
#include <vector>

#if defined(__APPLE__)
#include <mach/mach.h>
#elif defined(__linux__)
#include <fstream>
#include <unistd.h>
#endif

double peak_mb() {
    rusage usage{};
    getrusage(RUSAGE_SELF, &usage);
#if defined(__APPLE__)
    return static_cast<double>(usage.ru_maxrss) / (1024.0 * 1024.0);   // bytes
#else
    return static_cast<double>(usage.ru_maxrss) / 1024.0;              // kilobytes
#endif
}

double current_mb() {
#if defined(__APPLE__)
    mach_task_basic_info info{};
    mach_msg_type_number_t count = MACH_TASK_BASIC_INFO_COUNT;
    task_info(mach_task_self(), MACH_TASK_BASIC_INFO, reinterpret_cast<task_info_t>(&info), &count);
    return static_cast<double>(info.resident_size) / (1024.0 * 1024.0);
#elif defined(__linux__)
    std::ifstream statm("/proc/self/statm");
    long total = 0, resident = 0;
    statm >> total >> resident;                                         // in pages
    return static_cast<double>(resident) * static_cast<double>(sysconf(_SC_PAGESIZE)) / (1024.0 * 1024.0);
#else
    return -1.0;
#endif
}

// Tells the compiler that memory behind p may be read elsewhere, so the
// allocation and the writes cannot be removed (see the do-not-optimize entry:
// without it, Clang deletes malloc, the writes and free altogether).
inline void escape(void* p) { asm volatile("" : : "g"(p) : "memory"); }

void report(const char* when) { std::println("{:<42} current {:7.1f} MB, peak {:7.1f} MB", when, current_mb(), peak_mb()); }

int main() {
    report("at start");

    const std::size_t n = 50'000'000;                     // 400 MB of doubles
    double* raw = static_cast<double*>(std::malloc(n * sizeof(double)));
    escape(raw);
    report("after malloc of 400 MB (not touched)");

    for (std::size_t i = 0; i < n / 2; ++i) raw[i] = 1.0;  // touch half
    escape(raw);
    report("after writing to the first half");

    for (std::size_t i = n / 2; i < n; ++i) raw[i] = 1.0;  // touch the rest
    escape(raw);
    report("after writing to all of it");

    std::free(raw);
    report("after free");

    std::vector<double> v(n, 0.0);                          // allocate and write zeros
    escape(v.data());
    report("after std::vector<double>(n, 0.0)");
}
