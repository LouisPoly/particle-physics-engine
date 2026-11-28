#pragma once

#include "../memory/ParticlePool.hpp"
#include "SpatialHashGrid.hpp"
#include <cstdint>

namespace engine {

struct PhysicsConfig {
    Vec3 gravity{0.0f, -9.81f, 0.0f};
    Vec3 wind{0.0f, 0.0f, 0.0f};
    Vec3 attractorPos{0.0f, 0.0f, 0.0f};
    float attractorStrength = 6.0f;
    float vortexStrength = 4.5f;
    float dragCoefficient = 0.08f;
    float restitution = 0.72f;
    float domainHalfExtent = 4.0f;
    bool enableCollisions = true;
    bool enableVortex = true;
};

struct EmitterConfig {
    Vec3 origin{0.0f, 1.5f, 0.0f};
    Vec4 startColor{0.25f, 0.75f, 1.0f, 1.0f};
    Vec4 endColor{1.0f, 0.35f, 0.2f, 0.0f};
    float spawnRatePerSec = 18000.0f;
    float initialSpeed = 3.2f;
    float particleLifeSec = 4.5f;
    float particleRadius = 0.025f;
    bool active = true;
};

class PhysicsWorld {
public:
    PhysicsWorld();

    void fixedUpdate(float dt);
    void spawnBurst(size_t count, const Vec3& center, float speed, float spreadRadius = 0.35f);

    ParticlePool& pool() { return pool_; }
    const ParticlePool& pool() const { return pool_; }

    PhysicsConfig& physicsConfig() { return physicsCfg_; }
    const PhysicsConfig& physicsConfig() const { return physicsCfg_; }

    EmitterConfig& emitterConfig() { return emitterCfg_; }
    const EmitterConfig& emitterConfig() const { return emitterCfg_; }

    size_t lastCollisionChecks() const { return lastCollisionChecks_; }

private:
    ParticlePool pool_;
    SpatialHashGrid grid_;
    PhysicsConfig physicsCfg_{};
    EmitterConfig emitterCfg_{};
    float spawnAccumulator_ = 0.0f;
    size_t lastCollisionChecks_ = 0;
    uint32_t rngState_ = 0x13579BDFu;

    float nextRand01();
    void emitParticles(float dt);
    void integrateSymplecticEuler(float dt);
    void resolveBounds();
};

} // namespace engine
