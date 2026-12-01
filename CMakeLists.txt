cmake_minimum_required(VERSION 3.16)
project(particle-physics-engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_SANDBOX "Build interactive OpenGL + Dear ImGui sandbox" ON)
option(BUILD_TESTS "Build physics unit tests and spatial hash benchmark" ON)

add_library(particle_core STATIC
    src/physics/SpatialHashGrid.cpp
    src/physics/PhysicsWorld.cpp
)
target_include_directories(particle_core PUBLIC src)
if(MSVC)
    target_compile_options(particle_core PRIVATE /W4 /O2)
else()
    target_compile_options(particle_core PRIVATE -Wall -Wextra -Wpedantic -O3)
endif()

if(BUILD_TESTS)
    enable_testing()
    add_executable(particle_tests tests/test_physics.cpp)
    target_link_libraries(particle_tests PRIVATE particle_core)
    add_test(NAME PhysicsCoreTests COMMAND particle_tests)

    add_executable(particle_bench benchmarks/bench_spatial_hash.cpp)
    target_link_libraries(particle_bench PRIVATE particle_core)
endif()

if(BUILD_SANDBOX)
    include(FetchContent)
    find_package(OpenGL REQUIRED)

    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
    )
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(glfw)

    FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG v1.91.1
    )
    FetchContent_MakeAvailable(imgui)

    add_library(imgui_glfw_gl3 STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
    )
    target_include_directories(imgui_glfw_gl3 PUBLIC
        ${imgui_SOURCE_DIR}
        ${imgui_SOURCE_DIR}/backends
    )
    target_link_libraries(imgui_glfw_gl3 PUBLIC glfw OpenGL::GL)

    add_executable(particle_sandbox
        src/main.cpp
        src/renderer/Shader.cpp
        src/renderer/ParticleRenderer.cpp
        src/ui/GuiLayer.cpp
    )
    target_link_libraries(particle_sandbox PRIVATE
        particle_core
        imgui_glfw_gl3
        OpenGL::GL
        glfw
    )
endif()
