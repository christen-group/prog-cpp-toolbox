// Hardware performance counters with Linux perf_event_open.
//
// The processor counts events in hardware: cycles, instructions retired,
// cache misses, branch mispredictions. Linux gives a program access to these
// counters through the system call perf_event_open. The program counts them
// around two versions of the same loop (summing values >= 128 in random and
// in sorted data, as in the branch-prediction entry) and prints instructions
// per cycle and branch misses.
// Linux only: macOS has no public interface to the counters.

#if !defined(__linux__)
#error "perf_event_open is Linux only; on macOS use Instruments (Counters template) instead"
#endif

#include <algorithm>
#include <array>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <linux/perf_event.h>
#include <print>
#include <random>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <vector>

struct Event {
    const char* name;
    std::uint32_t type;
    std::uint64_t config;
    int fd = -1;
};

int open_counter(std::uint32_t type, std::uint64_t config) {
    perf_event_attr attr{};
    attr.size = sizeof(attr);
    attr.type = type;
    attr.config = config;
    attr.disabled = 1;          // start stopped
    attr.exclude_kernel = 1;    // count this program only, not the kernel
    attr.exclude_hv = 1;
    return static_cast<int>(syscall(SYS_perf_event_open, &attr, 0, -1, -1, 0));
}

std::int64_t sum_branch(const std::vector<std::uint8_t>& v) {
    std::int64_t s = 0;
    for (auto x : v)
        if (x >= 128) {
            s += x;
            asm volatile("");   // keep the conditional jump (see branch-prediction)
        }
    return s;
}

int main() {
    std::array<Event, 4> events{{
        {"cycles", PERF_TYPE_HARDWARE, PERF_COUNT_HW_CPU_CYCLES},
        {"instructions", PERF_TYPE_HARDWARE, PERF_COUNT_HW_INSTRUCTIONS},
        {"branch-misses", PERF_TYPE_HARDWARE, PERF_COUNT_HW_BRANCH_MISSES},
        {"cache-misses", PERF_TYPE_HARDWARE, PERF_COUNT_HW_CACHE_MISSES},
    }};
    for (auto& e : events) {
        e.fd = open_counter(e.type, e.config);
        if (e.fd < 0)
            std::println("{:<14} not available: {} (check /proc/sys/kernel/perf_event_paranoid; "
                         "virtual machines often hide the counters)", e.name, std::strerror(errno));
    }

    std::vector<std::uint8_t> data(20'000'000);
    std::mt19937_64 rng(1);
    for (auto& x : data) x = static_cast<std::uint8_t>(rng() & 0xff);
    std::vector<std::uint8_t> sorted = data;
    std::ranges::sort(sorted);

    for (const auto* input : {&data, &sorted}) {
        for (auto& e : events)
            if (e.fd >= 0) { ioctl(e.fd, PERF_EVENT_IOC_RESET, 0); ioctl(e.fd, PERF_EVENT_IOC_ENABLE, 0); }
        const std::int64_t s = sum_branch(*input);
        std::array<std::uint64_t, 4> count{};
        for (std::size_t i = 0; i < events.size(); ++i)
            if (events[i].fd >= 0) {
                ioctl(events[i].fd, PERF_EVENT_IOC_DISABLE, 0);
                if (read(events[i].fd, &count[i], sizeof(count[i])) != sizeof(count[i])) count[i] = 0;
            }
        std::println("{} data (sum {}):", input == &data ? "random" : "sorted", s);
        for (std::size_t i = 0; i < events.size(); ++i)
            if (events[i].fd >= 0) std::println("  {:<14} {:>14}", events[i].name, count[i]);
        if (events[0].fd >= 0 && events[1].fd >= 0 && count[0] > 0)
            std::println("  {:<14} {:>14.2f}", "instr./cycle", static_cast<double>(count[1]) / static_cast<double>(count[0]));
    }
    for (auto& e : events)
        if (e.fd >= 0) close(e.fd);
}
