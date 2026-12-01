#pragma once

#include "../core/Profiler.hpp"
#include "../physics/PhysicsWorld.hpp"

struct GLFWwindow;

namespace engine {

class GuiLayer {
public:
    bool init(GLFWwindow* window);
    void shutdown();
    void beginFrame();
    void draw(PhysicsWorld& world, const Profiler& profiler);
    void endFrame();
};

} // namespace engine
