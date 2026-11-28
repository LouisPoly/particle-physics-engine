#include "PhysicsWorld.hpp"
#include <algorithm>
#include <cmath>

namespace engine {

PhysicsWorld::PhysicsWorld() : grid_(0.08f) {}

float PhysicsWorld::nextRand01() {
    uint32_t x = rngState_;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rngState_ = x;
    return static_cast<float>(x & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
}

void PhysicsWorld::spawnBurst(size_t count, const Vec3& center, float speed, float spreadRadius) {
    for (size_t i = 0; i < count; ++i) {
        const float theta = nextRand01() * 6.2831853f;
        const float z = nextRand01() * 2.0f - 1.0f;
        const float r = std::sqrt(std::max(0.0f, 1.0f - z * z));
        const Vec3 dir{r * std::cos(theta), r * std::sin(theta), z};
        const float mag = speed * (0.4f + 0.6f * nextRand01());
        const float offsetDist = spreadRadius * std::cbrt(nextRand01());
        const Vec3 pos = center + dir * offsetDist;

        if (!pool_.spawn(pos, dir * mag, emitterCfg_.startColor,
                          emitterCfg_.particleLifeSec, emitterCfg_.particleRadius)) {
            break;
        }
    }
}

void PhysicsWorld::emitParticles(float dt) {
    if (!emitterCfg_.active || emitterCfg_.spawnRatePerSec <= 0.0f) return;
    spawnAccumulator_ += emitterCfg_.spawnRatePerSec * dt;
    const size_t toSpawn = static_cast<size_t>(spawnAccumulator_);
    spawnAccumulator_ -= static_cast<float>(toSpawn);

    for (size_t i = 0; i < toSpawn; ++i) {
        const float angle = nextRand01() * 6.2831853f;
        const float spread = 0.25f + 0.75f * nextRand01();
        const Vec3 vel{
            std::cos(angle) * emitterCfg_.initialSpeed * spread,
            (0.4f + 0.6f * nextRand01()) * emitterCfg_.initialSpeed * 0.6f,
            std::sin(angle) * emitterCfg_.initialSpeed * spread
        };
        const Vec3 jitter{
            (nextRand01() - 0.5f) * 0.2f,
            (nextRand01() - 0.5f) * 0.2f,
            (nextRand01() - 0.5f) * 0.2f
        };
        if (!pool_.spawn(emitterCfg_.origin + jitter, vel, emitterCfg_.startColor,
                          emitterCfg_.particleLifeSec * (0.7f + 0.3f * nextRand01()),
                          emitterCfg_.particleRadius)) {
            break;
        }
    }
}

void PhysicsWorld::integrateSymplecticEuler(float dt) {
    size_t i = 0;
    while (i < pool_.activeCount) {
        pool_.lifetimes[i] -= dt;
        if (pool_.lifetimes[i] <= 0.0f) {
            pool_.kill(i);
            continue;
        }

        pool_.prevPositions[i] = pool_.positions[i];

        Vec3 acc = physicsCfg_.gravity + physicsCfg_.wind;
        const Vec3 vel = pool_.velocities[i];
        const float speed = length(vel);
        if (speed > 1e-5f && physicsCfg_.dragCoefficient > 0.0f) {
            acc -= vel * (physicsCfg_.dragCoefficient * speed);
        }

        if (physicsCfg_.enableVortex) {
            const Vec3 toAttractor = physicsCfg_.attractorPos - pool_.positions[i];
            const float distSq = std::max(0.15f, lengthSq(toAttractor));
            acc += toAttractor * (physicsCfg_.attractorStrength / distSq);

            const Vec3 tangent{-toAttractor.z, 0.0f, toAttractor.x};
            acc += tangent * (physicsCfg_.vortexStrength / std::sqrt(distSq));
        }

        // Symplectic Euler: update velocity first, then position using new velocity
        pool_.velocities[i] += acc * dt;
        pool_.positions[i] += pool_.velocities[i] * dt;

        const float lifeRatio = std::clamp(pool_.lifetimes[i] / pool_.maxLifetimes[i], 0.0f, 1.0f);
        const float t = 1.0f - lifeRatio;
        const Vec4& c0 = emitterCfg_.startColor;
        const Vec4& c1 = emitterCfg_.endColor;
        pool_.colors[i] = {
            c0.r + (c1.r - c0.r) * t,
            c0.g + (c1.g - c0.g) * t,
            c0.b + (c1.b - c0.b) * t,
            lifeRatio
        };

        ++i;
    }
}

void PhysicsWorld::resolveBounds() {
    const float limit = physicsCfg_.domainHalfExtent;
    const float e = physicsCfg_.restitution;

    for (size_t i = 0; i < pool_.activeCount; ++i) {
        Vec3& p = pool_.positions[i];
        Vec3& v = pool_.velocities[i];
        const float r = pool_.radii[i];

        if (p.x - r < -limit) { p.x = -limit + r; v.x = std::abs(v.x) * e; }
        else if (p.x + r > limit) { p.x = limit - r; v.x = -std::abs(v.x) * e; }

        if (p.y - r < -limit) { p.y = -limit + r; v.y = std::abs(v.y) * e; }
        else if (p.y + r > limit) { p.y = limit - r; v.y = -std::abs(v.y) * e; }

        if (p.z - r < -limit) { p.z = -limit + r; v.z = std::abs(v.z) * e; }
        else if (p.z + r > limit) { p.z = limit - r; v.z = -std::abs(v.z) * e; }
    }
}

void PhysicsWorld::fixedUpdate(float dt) {
    emitParticles(dt);
    integrateSymplecticEuler(dt);

    if (physicsCfg_.enableCollisions && pool_.activeCount > 1) {
        lastCollisionChecks_ = grid_.resolveCollisions(pool_, physicsCfg_.restitution);
    } else {
        lastCollisionChecks_ = 0;
    }

    resolveBounds();
}

} // namespace engine
