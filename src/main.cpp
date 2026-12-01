#include "core/Profiler.hpp"
#include "core/Timer.hpp"
#include "physics/PhysicsWorld.hpp"
#include "renderer/GlLoader.hpp"
#include "renderer/ParticleRenderer.hpp"
#include "ui/GuiLayer.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <memory>

namespace {

engine::Mat4 multiplyMat4(const engine::Mat4& a, const engine::Mat4& b) {
    engine::Mat4 out{};
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += a.m[k * 4 + row] * b.m[col * 4 + k];
            }
            out.m[col * 4 + row] = sum;
        }
    }
    return out;
}

} // namespace

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Modern C++ / OpenGL Particle & Physics Engine", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create OpenGL 4.5 window\n";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!engine::gl::loadCoreFunctions()) {
        std::cerr << "Failed to load OpenGL 4.5 core functions\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    auto world = std::make_unique<engine::PhysicsWorld>();
    auto renderer = std::make_unique<engine::ParticleRenderer>();
    if (!renderer->init("assets/shaders/particle.vert", "assets/shaders/particle.frag")) {
        std::cerr << "Failed to load particle shaders\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    engine::GuiLayer gui;
    if (!gui.init(window)) {
        std::cerr << "Failed to initialize Dear ImGui\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    engine::Profiler profiler;
    constexpr double FIXED_DT = 1.0 / 60.0;
    double accumulator = 0.0;
    double currentTime = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        const double newTime = glfwGetTime();
        double frameTime = newTime - currentTime;
        if (frameTime > 0.25) frameTime = 0.25;
        currentTime = newTime;
        accumulator += frameTime;

        double physicsUs = 0.0;
        while (accumulator >= FIXED_DT) {
            engine::Timer t;
            world->fixedUpdate(static_cast<float>(FIXED_DT));
            physicsUs += t.elapsedMicroseconds();
            accumulator -= FIXED_DT;
        }

        int width = 1280, height = 720;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClearColor(0.03f, 0.04f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        const float aspect = static_cast<float>(width) / static_cast<float>(height > 0 ? height : 1);
        const engine::Vec3 eye{0.0f, 1.8f, 8.5f};
        const engine::Vec3 center{0.0f, 0.0f, 0.0f};
        const engine::Vec3 up{0.0f, 1.0f, 0.0f};
        const engine::Mat4 proj = engine::Mat4::perspective(0.785398f, aspect, 0.1f, 100.0f);
        const engine::Mat4 view = engine::Mat4::lookAt(eye, center, up);
        const engine::Mat4 viewProj = multiplyMat4(proj, view);

        const float alpha = static_cast<float>(accumulator / FIXED_DT);
        engine::Timer renderTimer;
        renderer->render(world->pool(), alpha, viewProj, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f});
        const double renderUs = renderTimer.elapsedMicroseconds();

        profiler.record({
            physicsUs,
            0.0,
            renderUs,
            frameTime * 1000.0,
            frameTime > 1e-6 ? 1.0 / frameTime : 60.0,
            world->pool().activeCount,
            world->lastCollisionChecks()
        });

        gui.beginFrame();
        gui.draw(*world, profiler);
        gui.endFrame();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    gui.shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
