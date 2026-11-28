#pragma once

#include "../memory/ParticlePool.hpp"
#include <array>
#include <cstdint>
#include <vector>

namespace engine {

/**
 * Allocation-free flat spatial hash grid for O(N) broad-phase collision detection.
 * Uses pre-allocated head/next index arrays instead of per-cell std::vector buckets.
 */
class SpatialHashGrid {
public:
    static constexpr size_t NUM_BUCKETS = 65536; // Power of 2
    static constexpr int32_t EMPTY = -1;

    explicit SpatialHashGrid(float cellSize = 0.08f);

    void setCellSize(float cellSize);
    float cellSize() const { return cellSize_; }

    void rebuild(const ParticlePool& pool);
    size_t resolveCollisions(ParticlePool& pool, float restitution);

private:
    float cellSize_;
    float invCellSize_;
    std::array<int32_t, NUM_BUCKETS> cellHeads_{};
    std::array<int32_t, ParticlePool::MAX_PARTICLES> nextInCell_{};

    static inline size_t hashCell(int32_t cx, int32_t cy, int32_t cz) {
        const uint32_t h = (static_cast<uint32_t>(cx) * 73856093u) ^
                           (static_cast<uint32_t>(cy) * 19349663u) ^
                           (static_cast<uint32_t>(cz) * 83492791u);
        return static_cast<size_t>(h & (NUM_BUCKETS - 1));
    }

    inline int32_t toCellCoord(float v) const {
        return static_cast<int32_t>(std::floor(v * invCellSize_));
    }
};

} // namespace engine
