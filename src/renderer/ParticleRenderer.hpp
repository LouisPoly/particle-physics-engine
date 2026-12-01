#pragma once

#include "../memory/ParticlePool.hpp"
#include "Shader.hpp"
#include <array>

namespace engine {

struct InstanceVertex {
    float x, y, z, radius;
    float r, g, b, a;
};

class ParticleRenderer {
public:
    ParticleRenderer() = default;
    ~ParticleRenderer();

    bool init(const std::string& vertPath, const std::string& fragPath);
    void render(const ParticlePool& pool, float alpha, const Mat4& viewProj,
                const Vec3& camRight, const Vec3& camUp);

private:
    Shader shader_;
    GLuint vao_ = 0;
    GLuint quadVbo_ = 0;
    GLuint instanceVbo_ = 0;
    std::array<InstanceVertex, ParticlePool::MAX_PARTICLES> staging_{};
};

} // namespace engine
