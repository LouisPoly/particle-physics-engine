#include "GuiLayer.hpp"
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

namespace engine {

bool GuiLayer::init(GLFWwindow* window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    if (!ImGui_ImplGlfw_InitForOpenGL(window, true)) return false;
    if (!ImGui_ImplOpenGL3_Init("#version 450")) return false;
    return true;
}

void GuiLayer::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void GuiLayer::beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void GuiLayer::draw(PhysicsWorld& world, const Profiler& profiler) {
    const FrameMetrics& m = profiler.latest();
    auto& phys = world.physicsConfig();
    auto& emit = world.emitterConfig();

    ImGui::Begin("Particle & Physics Sandbox");
    ImGui::Text("FPS: %.1f (%.2f ms)", m.fps, m.frameTimeMs);
    ImGui::Text("Active Particles: %zu / %zu", m.activeParticles, ParticlePool::MAX_PARTICLES);
    ImGui::Text("Physics Update: %.1f us | Broad-Phase Checks: %zu", m.physicsUpdateUs, m.collisionChecks);
    ImGui::PlotLines("FPS", profiler.fpsHistory().data(),
                     static_cast<int>(Profiler::HISTORY_SIZE), 0, nullptr, 0.0f, 144.0f, ImVec2(0, 50));

    ImGui::Separator();
    ImGui::Text("Physics Parameters");
    ImGui::SliderFloat("Gravity Y", &phys.gravity.y, -30.0f, 30.0f);
    ImGui::SliderFloat("Drag Coeff", &phys.dragCoefficient, 0.0f, 1.0f);
    ImGui::SliderFloat("Restitution", &phys.restitution, 0.0f, 1.0f);
    ImGui::SliderFloat("Vortex Strength", &phys.vortexStrength, 0.0f, 20.0f);
    ImGui::Checkbox("Enable Vortex", &phys.enableVortex);
    ImGui::Checkbox("Enable Collisions (Spatial Hash)", &phys.enableCollisions);

    ImGui::Separator();
    ImGui::Text("Emitter Controls");
    ImGui::Checkbox("Emitter Active", &emit.active);
    ImGui::SliderFloat("Spawn Rate (/s)", &emit.spawnRatePerSec, 0.0f, 50000.0f);
    ImGui::SliderFloat("Initial Speed", &emit.initialSpeed, 0.5f, 15.0f);
    if (ImGui::Button("Spawn 10,000 Burst")) {
        world.spawnBurst(10000, {0.0f, 0.5f, 0.0f}, 6.0f);
    }
    ImGui::SameLine();
    if (ImGui::Button("Clear Pool")) {
        world.pool().clear();
    }

    ImGui::End();
}

void GuiLayer::endFrame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

} // namespace engine
