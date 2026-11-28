#include "../src/memory/ParticlePool.hpp"
#include "../src/physics/PhysicsWorld.hpp"
#include "../src/physics/SpatialHashGrid.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>

using namespace engine;

static void testSoAPoolAlignmentAndSwapPop() {
    auto pool = std::make_unique<ParticlePool>();
    assert(reinterpret_cast<uintptr_t>(pool->positions.data()) % 64 == 0);
    assert(reinterpret_cast<uintptr_t>(pool->velocities.data()) % 64 == 0);

    assert(pool->spawn({1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1, 0, 0, 1}, 5.0f, 0.1f));
    assert(pool->spawn({2.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0, 1, 0, 1}, 5.0f, 0.1f));
    assert(pool->spawn({3.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0, 0, 1, 1}, 5.0f, 0.1f));
    assert(pool->activeCount == 3);

    pool->kill(0);
    assert(pool->activeCount == 2);
    assert(std::abs(pool->positions[0].x - 3.0f) < 1e-5f);
    std::cout << "[PASS] SoA ParticlePool alignment & O(1) swap-and-pop\n";
}

static void testSpatialHashCollisionResolution() {
    auto pool = std::make_unique<ParticlePool>();
    pool->spawn({0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1, 1, 1, 1}, 5.0f, 0.05f);
    pool->spawn({0.05f, 0.0f, 0.0f}, {-1.0f, 0.0f, 0.0f}, {1, 1, 1, 1}, 5.0f, 0.05f);

    SpatialHashGrid grid(0.12f);
    const size_t checks = grid.resolveCollisions(*pool, 1.0f);
    assert(checks >= 1);

    const float dist = length(pool->positions[1] - pool->positions[0]);
    assert(dist >= 0.099f);
    assert(pool->velocities[0].x < 0.0f);
    assert(pool->velocities[1].x > 0.0f);
    std::cout << "[PASS] SpatialHashGrid collision separation & elastic impulse\n";
}

static void testPhysicsWorldSimulationStep() {
    auto world = std::make_unique<PhysicsWorld>();
    world->emitterConfig().active = false;
    world->spawnBurst(5000, {0.0f, 0.0f, 0.0f}, 4.0f);
    assert(world->pool().activeCount == 5000);

    for (int step = 0; step < 30; ++step) {
        world->fixedUpdate(1.0f / 60.0f);
    }

    assert(world->pool().activeCount == 5000);
    const float limit = world->physicsConfig().domainHalfExtent;
    for (size_t i = 0; i < world->pool().activeCount; ++i) {
        assert(std::abs(world->pool().positions[i].x) <= limit + 1e-3f);
        assert(std::abs(world->pool().positions[i].y) <= limit + 1e-3f);
        assert(std::abs(world->pool().positions[i].z) <= limit + 1e-3f);
    }
    std::cout << "[PASS] PhysicsWorld Symplectic Euler + bounds containment (5,000 particles)\n";
}

int main() {
    testSoAPoolAlignmentAndSwapPop();
    testSpatialHashCollisionResolution();
    testPhysicsWorldSimulationStep();
    std::cout << "ALL PARTICLE PHYSICS TESTS PASSED.\n";
    return 0;
}
