#pragma once

#include "../math/Math.hpp"
#include "GlLoader.hpp"
#include <string>

namespace engine {

class Shader {
public:
    Shader() = default;
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    bool loadFromFiles(const std::string& vertPath, const std::string& fragPath);
    bool loadFromSource(const std::string& vertSrc, const std::string& fragSrc);
    void use() const;

    void setMat4(const char* name, const Mat4& mat) const;
    void setVec3(const char* name, const Vec3& v) const;

private:
    GLuint programId_ = 0;

    static GLuint compileStage(GLenum type, const std::string& source);
};

} // namespace engine
