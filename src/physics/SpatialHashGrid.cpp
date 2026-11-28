#include "SpatialHashGrid.hpp"
#include <algorithm>
#include <cmath>

namespace engine {

SpatialHashGrid::SpatialHashGrid(float cellSize)
    : cellSize_(std::max(0.01f, cellSize)),
      invCellSize_(1.0f / std::max(0.01f, cellSize)) {
    std::fill(cellHeads_.begin(), cellHeads_.end(), EMPTY);
    std::fill(nextInCell_.begin(), nextInCell_.end(), EMPTY);
}

void SpatialHashGrid::setCellSize(float cellSize) {
    cellSize_ = std::max(0.01f, cellSize);
    invCellSize_ = 1.0f / cellSize_;
}

void SpatialHashGrid::rebuild(const ParticlePool& pool) {
    std::fill(cellHeads_.begin(), cellHeads_.end(), EMPTY);

    const size_t count = pool.activeCount;
    for (size_t i = 0; i < count; ++i) {
        const Vec3& p = pool.positions[i];
        const size_t bucket = hashCell(toCellCoord(p.x), toCellCoord(p.y), toCellCoord(p.z));
        nextInCell_[i] = cellHeads_[bucket];
        cellHeads_[bucket] = static_cast<int32_t>(i);
    }
}

size_t SpatialHashGrid::resolveCollisions(ParticlePool& pool, float restitution) {
    rebuild(pool);

    size_t checks = 0;
    const size_t count = pool.activeCount;

    for (size_t i = 0; i < count; ++i) {
        const Vec3 posA = pool.positions[i];
        const float rA = pool.radii[i];
        const int32_t cx = toCellCoord(posA.x);
        const int32_t cy = toCellCoord(posA.y);
        const int32_t cz = toCellCoord(posA.z);

        for (int32_t dz = -1; dz <= 1; ++dz) {
            for (int32_t dy = -1; dy <= 1; ++dy) {
                for (int32_t dx = -1; dx <= 1; ++dx) {
                    const size_t bucket = hashCell(cx + dx, cy + dy, cz + dz);
                    int32_t j = cellHeads_[bucket];

                    while (j != EMPTY) {
                        const size_t idxB = static_cast<size_t>(j);
                        if (idxB > i) {
                            ++checks;
                            const Vec3 delta = pool.positions[idxB] - pool.positions[i];
                            const float minDist = rA + pool.radii[idxB];
                            const float distSq = lengthSq(delta);

                            if (distSq < minDist * minDist && distSq > 1e-10f) {
                                const float dist = std::sqrt(distSq);
                                const Vec3 normal = delta / dist;
                                const float penetration = 0.5f * (minDist - dist);

                                pool.positions[i] -= normal * penetration;
                                pool.positions[idxB] += normal * penetration;

                                const Vec3 relVel = pool.velocities[idxB] - pool.velocities[i];
                                const float velAlongNormal = dot(relVel, normal);
                                if (velAlongNormal < 0.0f) {
                                    const float jImpulse = -0.5f * (1.0f + restitution) * velAlongNormal;
                                    const Vec3 impulse = normal * jImpulse;
                                    pool.velocities[i] -= impulse;
                                    pool.velocities[idxB] += impulse;
                                }
                            }
                        }
                        j = nextInCell_[idxB];
                    }
                }
            }
        }
    }

    return checks;
}

} // namespace engine
