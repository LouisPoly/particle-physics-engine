#include "ParticleRenderer.hpp"

namespace engine {

ParticleRenderer::~ParticleRenderer() {
    if (instanceVbo_) gl::DeleteBuffers(1, &instanceVbo_);
    if (quadVbo_) gl::DeleteBuffers(1, &quadVbo_);
    if (vao_) gl::DeleteVertexArrays(1, &vao_);
}

bool ParticleRenderer::init(const std::string& vertPath, const std::string& fragPath) {
    if (!shader_.loadFromFiles(vertPath, fragPath)) {
        return false;
    }

    static constexpr float kQuadVerts[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
         1.0f,  1.0f,
        -1.0f,  1.0f
    };

    gl::GenVertexArrays(1, &vao_);
    gl::BindVertexArray(vao_);

    gl::GenBuffers(1, &quadVbo_);
    gl::BindBuffer(GL_ARRAY_BUFFER, quadVbo_);
    gl::BufferData(GL_ARRAY_BUFFER, sizeof(kQuadVerts), kQuadVerts, GL_STATIC_DRAW);
    gl::EnableVertexAttribArray(0);
    gl::VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    gl::VertexAttribDivisor(0, 0);

    gl::GenBuffers(1, &instanceVbo_);
    gl::BindBuffer(GL_ARRAY_BUFFER, instanceVbo_);
    gl::BufferData(GL_ARRAY_BUFFER, sizeof(InstanceVertex) * ParticlePool::MAX_PARTICLES, nullptr, GL_STREAM_DRAW);

    gl::EnableVertexAttribArray(1);
    gl::VertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceVertex), nullptr);
    gl::VertexAttribDivisor(1, 1);

    gl::EnableVertexAttribArray(2);
    gl::VertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceVertex),
                            reinterpret_cast<const void*>(4 * sizeof(float)));
    gl::VertexAttribDivisor(2, 1);

    gl::BindVertexArray(0);
    return true;
}

void ParticleRenderer::render(const ParticlePool& pool, float alpha, const Mat4& viewProj,
                              const Vec3& camRight, const Vec3& camUp) {
    const size_t count = pool.activeCount;
    if (count == 0) return;

    for (size_t i = 0; i < count; ++i) {
        const Vec3& prev = pool.prevPositions[i];
        const Vec3& curr = pool.positions[i];
        const Vec4& c = pool.colors[i];

        staging_[i] = InstanceVertex{
            prev.x + (curr.x - prev.x) * alpha,
            prev.y + (curr.y - prev.y) * alpha,
            prev.z + (curr.z - prev.z) * alpha,
            pool.radii[i],
            c.r, c.g, c.b, c.a
        };
    }

    gl::BindBuffer(GL_ARRAY_BUFFER, instanceVbo_);
    gl::BufferSubData(GL_ARRAY_BUFFER, 0, static_cast<GLsizeiptr>(count * sizeof(InstanceVertex)),
                      staging_.data());

    shader_.use();
    shader_.setMat4("uViewProj", viewProj);
    shader_.setVec3("uCameraRight", camRight);
    shader_.setVec3("uCameraUp", camUp);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    gl::BindVertexArray(vao_);
    gl::DrawArraysInstanced(GL_TRIANGLE_FAN, 0, 4, static_cast<GLsizei>(count));
    gl::BindVertexArray(0);
}

} // namespace engine
