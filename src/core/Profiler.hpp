#pragma once

#include <array>
#include <cstddef>

namespace engine {

struct FrameMetrics {
    double physicsUpdateUs = 0.0;
    double collisionUs = 0.0;
    double renderUploadUs = 0.0;
    double frameTimeMs = 16.666;
    double fps = 60.0;
    size_t activeParticles = 0;
    size_t collisionChecks = 0;
};

class Profiler {
public:
    static constexpr size_t HISTORY_SIZE = 120;

    void record(const FrameMetrics& sample) {
        latest_ = sample;
        fpsHistory_[cursor_] = static_cast<float>(sample.fps);
        physicsHistoryUs_[cursor_] = static_cast<float>(sample.physicsUpdateUs);
        cursor_ = (cursor_ + 1) % HISTORY_SIZE;
    }

    const FrameMetrics& latest() const { return latest_; }
    const std::array<float, HISTORY_SIZE>& fpsHistory() const { return fpsHistory_; }
    const std::array<float, HISTORY_SIZE>& physicsHistoryUs() const { return physicsHistoryUs_; }

private:
    FrameMetrics latest_{};
    std::array<float, HISTORY_SIZE> fpsHistory_{};
    std::array<float, HISTORY_SIZE> physicsHistoryUs_{};
    size_t cursor_ = 0;
};

} // namespace engine
