// Array of structs (AoS) versus struct of arrays (SoA).
//
// N particles with position, velocity and some further fields. AoS stores
// each particle as one struct, the particles one after another. SoA stores
// one array per field. A loop that uses only two fields reads every byte of
// every struct in AoS, but only the two arrays it needs in SoA, and can be
// vectorised more easily.

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <print>
#include <vector>

using Clock = std::chrono::steady_clock;

// Array of structs: 8 doubles = 64 bytes per particle, one cache line.
struct Particle {
    double x, y, z;      // position
    double vx, vy, vz;   // velocity
    double mass, charge;
};

// Struct of arrays: one contiguous array per field.
struct Particles {
    std::vector<double> x, y, z, vx, vy, vz, mass, charge;
};

void move_aos(std::vector<Particle>& p, double dt) {
    for (auto& q : p) q.x += q.vx * dt;
}

void move_soa(Particles& p, double dt) {
    const std::size_t n = p.x.size();
    double* x = p.x.data();
    const double* vx = p.vx.data();
    for (std::size_t i = 0; i < n; ++i) x[i] += vx[i] * dt;
}

template <class F>
double median_ms(F f, int repeats) {
    std::vector<double> times;
    for (int i = 0; i < repeats; ++i) {
        const auto t0 = Clock::now();
        f();
        times.push_back(std::chrono::duration<double, std::milli>(Clock::now() - t0).count());
    }
    std::ranges::sort(times);
    return times[times.size() / 2];
}

int main() {
    const std::size_t n = 10'000'000;
    std::vector<Particle> aos(n, Particle{0, 0, 0, 1, 1, 1, 1, 0});
    Particles soa;
    for (auto* field : {&soa.x, &soa.y, &soa.z, &soa.vx, &soa.vy, &soa.vz, &soa.mass, &soa.charge})
        field->assign(n, 0.0);
    std::ranges::fill(soa.vx, 1.0);

    std::println("particles: {}, bytes per particle: {}, data: {} MB in either layout",
                 n, sizeof(Particle), n * sizeof(Particle) / (1024 * 1024));
    const double t_aos = median_ms([&] { move_aos(aos, 0.01); }, 9);
    const double t_soa = median_ms([&] { move_soa(soa, 0.01); }, 9);
    std::println("update x += vx dt, AoS: {:7.2f} ms (reads all 64 bytes per particle)", t_aos);
    std::println("update x += vx dt, SoA: {:7.2f} ms (reads 16 bytes per particle)", t_soa);
    std::println("SoA is {:.1f} times faster; check: {} = {}", t_aos / t_soa, aos[0].x, soa.x[0]);
}
