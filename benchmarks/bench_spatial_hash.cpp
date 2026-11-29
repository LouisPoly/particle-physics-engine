#include "../src/core/Timer.hpp"
#include "../src/physics/PhysicsWorld.hpp"
#include <iostream>
#include <memory>

int main() {
    auto world = std::make_unique<engine::PhysicsWorld>();
    world->emitterConfig().active = false;
    world->physicsConfig().enableCollisions = true;

    constexpr size_t COUNT = 50000;
    world->spawnBurst(COUNT, {0.0f, 0.0f, 0.0f}, 3.5f, 3.5f);

    double totalMs = 0.0;
    constexpr int STEPS = 30;
    for (int i = 0; i < STEPS; ++i) {
        engine::Timer t;
        world->fixedUpdate(1.0f / 60.0f);
        totalMs += t.elapsedMicroseconds() / 1000.0;
    }

    const double avgMs = totalMs / STEPS;
    std::cout << "Particles: " << world->pool().activeCount
              << " | Avg Physics + SpatialHash Step: " << avgMs << " ms"
              << " | Last Checks: " << world->lastCollisionChecks() << "\n";
    return 0;
}
