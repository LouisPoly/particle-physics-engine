#include "Shader.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

namespace engine {

Shader::~Shader() {
    if (programId_ != 0 && gl::DeleteProgram) {
        gl::DeleteProgram(programId_);
    }
}

bool Shader::loadFromFiles(const std::string& vertPath, const std::string& fragPath) {
    auto readAll = [](const std::string& path, std::string& out) -> bool {
        std::ifstream file(path);
        if (!file.is_open()) return false;
        std::ostringstream ss;
        ss << file.rdbuf();
        out = ss.str();
        return true;
    };

    std::string vertSrc;
    std::string fragSrc;
    if (!readAll(vertPath, vertSrc) || !readAll(fragPath, fragSrc)) {
        return false;
    }
    return loadFromSource(vertSrc, fragSrc);
}

bool Shader::loadFromSource(const std::string& vertSrc, const std::string& fragSrc) {
    const GLuint vs = compileStage(GL_VERTEX_SHADER, vertSrc);
    const GLuint fs = compileStage(GL_FRAGMENT_SHADER, fragSrc);
    if (vs == 0 || fs == 0) {
        if (vs) gl::DeleteShader(vs);
        if (fs) gl::DeleteShader(fs);
        return false;
    }

    programId_ = gl::CreateProgram();
    gl::AttachShader(programId_, vs);
    gl::AttachShader(programId_, fs);
    gl::LinkProgram(programId_);

    GLint ok = 0;
    gl::GetProgramiv(programId_, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        gl::GetProgramInfoLog(programId_, sizeof(log), nullptr, log);
        std::cerr << "[Shader] Link error: " << log << '\n';
        gl::DeleteProgram(programId_);
        programId_ = 0;
    }

    gl::DeleteShader(vs);
    gl::DeleteShader(fs);
    return programId_ != 0;
}

GLuint Shader::compileStage(GLenum type, const std::string& source) {
    const GLuint id = gl::CreateShader(type);
    const char* srcPtr = source.c_str();
    gl::ShaderSource(id, 1, &srcPtr, nullptr);
    gl::CompileShader(id);

    GLint ok = 0;
    gl::GetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        gl::GetShaderInfoLog(id, sizeof(log), nullptr, log);
        std::cerr << "[Shader] Compile error: " << log << '\n';
        gl::DeleteShader(id);
        return 0;
    }
    return id;
}

void Shader::use() const {
    if (programId_ != 0) gl::UseProgram(programId_);
}

void Shader::setMat4(const char* name, const Mat4& mat) const {
    const GLint loc = gl::GetUniformLocation(programId_, name);
    if (loc >= 0) gl::UniformMatrix4fv(loc, 1, GL_FALSE, mat.m);
}

void Shader::setVec3(const char* name, const Vec3& v) const {
    const GLint loc = gl::GetUniformLocation(programId_, name);
    if (loc >= 0) gl::Uniform3f(loc, v.x, v.y, v.z);
}

} // namespace engine
