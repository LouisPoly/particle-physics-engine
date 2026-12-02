#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstddef>
#include <cstdint>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include <GL/gl.h>

#ifndef APIENTRY
#define APIENTRY
#endif

using GLchar = char;
using GLsizeiptr = std::ptrdiff_t;

#ifndef GL_ARRAY_BUFFER
constexpr GLenum GL_ARRAY_BUFFER = 0x8892;
#endif
#ifndef GL_STREAM_DRAW
constexpr GLenum GL_STREAM_DRAW = 0x88E0;
#endif
#ifndef GL_STATIC_DRAW
constexpr GLenum GL_STATIC_DRAW = 0x88E4;
#endif
#ifndef GL_VERTEX_SHADER
constexpr GLenum GL_VERTEX_SHADER = 0x8B31;
#endif
#ifndef GL_FRAGMENT_SHADER
constexpr GLenum GL_FRAGMENT_SHADER = 0x8B30;
#endif
#ifndef GL_COMPILE_STATUS
constexpr GLenum GL_COMPILE_STATUS = 0x8B81;
#endif
#ifndef GL_LINK_STATUS
constexpr GLenum GL_LINK_STATUS = 0x8B82;
#endif

namespace engine::gl {

using PFNGLGENVERTEXARRAYSPROC = void(APIENTRY*)(GLsizei, GLuint*);
using PFNGLBINDVERTEXARRAYPROC = void(APIENTRY*)(GLuint);
using PFNGLDELETEVERTEXARRAYSPROC = void(APIENTRY*)(GLsizei, const GLuint*);
using PFNGLGENBUFFERSPROC = void(APIENTRY*)(GLsizei, GLuint*);
using PFNGLBINDBUFFERPROC = void(APIENTRY*)(GLenum, GLuint);
using PFNGLBUFFERDATAPROC = void(APIENTRY*)(GLenum, GLsizeiptr, const void*, GLenum);
using PFNGLBUFFERSUBDATAPROC = void(APIENTRY*)(GLenum, GLsizeiptr, GLsizeiptr, const void*);
using PFNGLDELETEBUFFERSPROC = void(APIENTRY*)(GLsizei, const GLuint*);
using PFNGLENABLEVERTEXATTRIBARRAYPROC = void(APIENTRY*)(GLuint);
using PFNGLVERTEXATTRIBPOINTERPROC = void(APIENTRY*)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
using PFNGLVERTEXATTRIBDIVISORPROC = void(APIENTRY*)(GLuint, GLuint);
using PFNGLCREATESHADERPROC = GLuint(APIENTRY*)(GLenum);
using PFNGLSHADERSOURCEPROC = void(APIENTRY*)(GLuint, GLsizei, const GLchar* const*, const GLint*);
using PFNGLCOMPILESHADERPROC = void(APIENTRY*)(GLuint);
using PFNGLGETSHADERIVPROC = void(APIENTRY*)(GLuint, GLenum, GLint*);
using PFNGLGETSHADERINFOLOGPROC = void(APIENTRY*)(GLuint, GLsizei, GLsizei*, GLchar*);
using PFNGLDELETESHADERPROC = void(APIENTRY*)(GLuint);
using PFNGLCREATEPROGRAMPROC = GLuint(APIENTRY*)();
using PFNGLATTACHSHADERPROC = void(APIENTRY*)(GLuint, GLuint);
using PFNGLLINKPROGRAMPROC = void(APIENTRY*)(GLuint);
using PFNGLGETPROGRAMIVPROC = void(APIENTRY*)(GLuint, GLenum, GLint*);
using PFNGLGETPROGRAMINFOLOGPROC = void(APIENTRY*)(GLuint, GLsizei, GLsizei*, GLchar*);
using PFNGLUSEPROGRAMPROC = void(APIENTRY*)(GLuint);
using PFNGLDELETEPROGRAMPROC = void(APIENTRY*)(GLuint);
using PFNGLGETUNIFORMLOCATIONPROC = GLint(APIENTRY*)(GLuint, const GLchar*);
using PFNGLUNIFORMMATRIX4FVPROC = void(APIENTRY*)(GLint, GLsizei, GLboolean, const GLfloat*);
using PFNGLUNIFORM3FPROC = void(APIENTRY*)(GLint, GLfloat, GLfloat, GLfloat);
using PFNGLDRAWARRAYSINSTANCEDPROC = void(APIENTRY*)(GLenum, GLint, GLsizei, GLsizei);

inline PFNGLGENVERTEXARRAYSPROC GenVertexArrays = nullptr;
inline PFNGLBINDVERTEXARRAYPROC BindVertexArray = nullptr;
inline PFNGLDELETEVERTEXARRAYSPROC DeleteVertexArrays = nullptr;
inline PFNGLGENBUFFERSPROC GenBuffers = nullptr;
inline PFNGLBINDBUFFERPROC BindBuffer = nullptr;
inline PFNGLBUFFERDATAPROC BufferData = nullptr;
inline PFNGLBUFFERSUBDATAPROC BufferSubData = nullptr;
inline PFNGLDELETEBUFFERSPROC DeleteBuffers = nullptr;
inline PFNGLENABLEVERTEXATTRIBARRAYPROC EnableVertexAttribArray = nullptr;
inline PFNGLVERTEXATTRIBPOINTERPROC VertexAttribPointer = nullptr;
inline PFNGLVERTEXATTRIBDIVISORPROC VertexAttribDivisor = nullptr;
inline PFNGLCREATESHADERPROC CreateShader = nullptr;
inline PFNGLSHADERSOURCEPROC ShaderSource = nullptr;
inline PFNGLCOMPILESHADERPROC CompileShader = nullptr;
inline PFNGLGETSHADERIVPROC GetShaderiv = nullptr;
inline PFNGLGETSHADERINFOLOGPROC GetShaderInfoLog = nullptr;
inline PFNGLDELETESHADERPROC DeleteShader = nullptr;
inline PFNGLCREATEPROGRAMPROC CreateProgram = nullptr;
inline PFNGLATTACHSHADERPROC AttachShader = nullptr;
inline PFNGLLINKPROGRAMPROC LinkProgram = nullptr;
inline PFNGLGETPROGRAMIVPROC GetProgramiv = nullptr;
inline PFNGLGETPROGRAMINFOLOGPROC GetProgramInfoLog = nullptr;
inline PFNGLUSEPROGRAMPROC UseProgram = nullptr;
inline PFNGLDELETEPROGRAMPROC DeleteProgram = nullptr;
inline PFNGLGETUNIFORMLOCATIONPROC GetUniformLocation = nullptr;
inline PFNGLUNIFORMMATRIX4FVPROC UniformMatrix4fv = nullptr;
inline PFNGLUNIFORM3FPROC Uniform3f = nullptr;
inline PFNGLDRAWARRAYSINSTANCEDPROC DrawArraysInstanced = nullptr;

inline bool loadCoreFunctions() {
    GenVertexArrays = reinterpret_cast<PFNGLGENVERTEXARRAYSPROC>(glfwGetProcAddress("glGenVertexArrays"));
    BindVertexArray = reinterpret_cast<PFNGLBINDVERTEXARRAYPROC>(glfwGetProcAddress("glBindVertexArray"));
    DeleteVertexArrays = reinterpret_cast<PFNGLDELETEVERTEXARRAYSPROC>(glfwGetProcAddress("glDeleteVertexArrays"));
    GenBuffers = reinterpret_cast<PFNGLGENBUFFERSPROC>(glfwGetProcAddress("glGenBuffers"));
    BindBuffer = reinterpret_cast<PFNGLBINDBUFFERPROC>(glfwGetProcAddress("glBindBuffer"));
    BufferData = reinterpret_cast<PFNGLBUFFERDATAPROC>(glfwGetProcAddress("glBufferData"));
    BufferSubData = reinterpret_cast<PFNGLBUFFERSUBDATAPROC>(glfwGetProcAddress("glBufferSubData"));
    DeleteBuffers = reinterpret_cast<PFNGLDELETEBUFFERSPROC>(glfwGetProcAddress("glDeleteBuffers"));
    EnableVertexAttribArray = reinterpret_cast<PFNGLENABLEVERTEXATTRIBARRAYPROC>(glfwGetProcAddress("glEnableVertexAttribArray"));
    VertexAttribPointer = reinterpret_cast<PFNGLVERTEXATTRIBPOINTERPROC>(glfwGetProcAddress("glVertexAttribPointer"));
    VertexAttribDivisor = reinterpret_cast<PFNGLVERTEXATTRIBDIVISORPROC>(glfwGetProcAddress("glVertexAttribDivisor"));
    CreateShader = reinterpret_cast<PFNGLCREATESHADERPROC>(glfwGetProcAddress("glCreateShader"));
    ShaderSource = reinterpret_cast<PFNGLSHADERSOURCEPROC>(glfwGetProcAddress("glShaderSource"));
    CompileShader = reinterpret_cast<PFNGLCOMPILESHADERPROC>(glfwGetProcAddress("glCompileShader"));
    GetShaderiv = reinterpret_cast<PFNGLGETSHADERIVPROC>(glfwGetProcAddress("glGetShaderiv"));
    GetShaderInfoLog = reinterpret_cast<PFNGLGETSHADERINFOLOGPROC>(glfwGetProcAddress("glGetShaderInfoLog"));
    DeleteShader = reinterpret_cast<PFNGLDELETESHADERPROC>(glfwGetProcAddress("glDeleteShader"));
    CreateProgram = reinterpret_cast<PFNGLCREATEPROGRAMPROC>(glfwGetProcAddress("glCreateProgram"));
    AttachShader = reinterpret_cast<PFNGLATTACHSHADERPROC>(glfwGetProcAddress("glAttachShader"));
    LinkProgram = reinterpret_cast<PFNGLLINKPROGRAMPROC>(glfwGetProcAddress("glLinkProgram"));
    GetProgramiv = reinterpret_cast<PFNGLGETPROGRAMIVPROC>(glfwGetProcAddress("glGetProgramiv"));
    GetProgramInfoLog = reinterpret_cast<PFNGLGETPROGRAMINFOLOGPROC>(glfwGetProcAddress("glGetProgramInfoLog"));
    UseProgram = reinterpret_cast<PFNGLUSEPROGRAMPROC>(glfwGetProcAddress("glUseProgram"));
    DeleteProgram = reinterpret_cast<PFNGLDELETEPROGRAMPROC>(glfwGetProcAddress("glDeleteProgram"));
    GetUniformLocation = reinterpret_cast<PFNGLGETUNIFORMLOCATIONPROC>(glfwGetProcAddress("glGetUniformLocation"));
    UniformMatrix4fv = reinterpret_cast<PFNGLUNIFORMMATRIX4FVPROC>(glfwGetProcAddress("glUniformMatrix4fv"));
    Uniform3f = reinterpret_cast<PFNGLUNIFORM3FPROC>(glfwGetProcAddress("glUniform3f"));
    DrawArraysInstanced = reinterpret_cast<PFNGLDRAWARRAYSINSTANCEDPROC>(glfwGetProcAddress("glDrawArraysInstanced"));

    return GenVertexArrays && BindVertexArray && GenBuffers && CreateShader &&
           CreateProgram && DrawArraysInstanced;
}

} // namespace engine::gl
