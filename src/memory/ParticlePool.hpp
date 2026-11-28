#pragma once

#include "../math/Math.hpp"
#include <array>
#include <cstddef>

namespace engine {

/**
 * Cache-aligned Structure-of-Arrays (SoA) particle pool.
 * Pre-allocates all storage up front so simulation ticks perform zero heap allocations.
 */
class ParticlePool {
public:
    static constexpr size_t MAX_PARTICLES = 131072; // 2^17

    alignas(64) std::array<Vec3, MAX_PARTICLES> positions{};
    alignas(64) std::array<Vec3, MAX_PARTICLES> prevPositions{};
    alignas(64) std::array<Vec3, MAX_PARTICLES> velocities{};
    alignas(64) std::array<Vec4, MAX_PARTICLES> colors{};
    alignas(64) std::array<float, MAX_PARTICLES> lifetimes{};
    alignas(64) std::array<float, MAX_PARTICLES> maxLifetimes{};
    alignas(64) std::array<float, MAX_PARTICLES> radii{};

    size_t activeCount = 0;

    bool spawn(const Vec3& pos, const Vec3& vel, const Vec4& color, float life, float radius) {
        if (activeCount >= MAX_PARTICLES) return false;
        const size_t i = activeCount++;
        positions[i] = pos;
        prevPositions[i] = pos;
        velocities[i] = vel;
        colors[i] = color;
        lifetimes[i] = life;
        maxLifetimes[i] = life;
        radii[i] = radius;
        return true;
    }

    void kill(size_t index) {
        if (index >= activeCount) return;
        const size_t last = activeCount - 1;
        if (index != last) {
            positions[index] = positions[last];
            prevPositions[index] = prevPositions[last];
            velocities[index] = velocities[last];
            colors[index] = colors[last];
            lifetimes[index] = lifetimes[last];
            maxLifetimes[index] = maxLifetimes[last];
            radii[index] = radii[last];
        }
        --activeCount;
    }

    void clear() { activeCount = 0; }
};

} // namespace engine
