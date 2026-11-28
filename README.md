# Particle & Physics Engine in Modern C++ / OpenGL

**Tech Stack:** Modern C++17, OpenGL 4.5 Core, GLFW 3.4, GLSL 450, Dear ImGui, CMake

---

## Overview

A real-time 2D/3D particle simulation sandbox written in Modern C++17 and OpenGL 4.5. Built around a cache-aligned Structure-of-Arrays (SoA) memory pool, Symplectic Euler integration, an allocation-free Spatial Hash Grid for broad-phase collision detection, and hardware-instanced rendering.

### Key Features
* **Structure-of-Arrays (SoA) Memory Pool:** Pre-allocates `131,072` particles in 64-byte aligned contiguous arrays (`alignas(64)`) with $O(1)$ swap-and-pop removal and zero per-frame heap allocations.
* **Symplectic Euler Integration:** Updates velocity prior to position ($v_{t+1} = v_t + a_t \Delta t$, $x_{t+1} = x_t + v_{t+1} \Delta t$) with configurable gravity, linear wind, quadratic air drag, vortex attractors, and elastic boundary collisions.
* **Allocation-Free Spatial Hash Grid:** Flat head/next index arrays across `65,536` hash buckets with $3 \times 3 \times 3$ neighbor queries, cutting broad-phase collision cost from $\mathcal{O}(N^2)$ to $\mathcal{O}(N)$ average.
* **Instanced OpenGL 4.5 Rendering:** Single `glDrawArraysInstanced` draw call with `GL_STREAM_DRAW` instance attribute streaming and GLSL billboard shaders with additive blending.
* **Dear ImGui Telemetry Overlay:** Live sliders for physics parameters, emitter controls, burst spawning, and real-time FPS/CPU timing graphs.

---

## Quickstart & Build

### 1. Build & Run Physics Unit Tests + Spatial Hash Benchmark (Headless)
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_SANDBOX=OFF -DBUILD_TESTS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/particle_bench
```

### 2. Build Interactive OpenGL 4.5 + Dear ImGui Sandbox
Requires OpenGL development headers (`libgl1-mesa-dev xorg-dev` on Ubuntu, or standard Windows SDK on MSVC):
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_SANDBOX=ON
cmake --build build -j
./build/particle_sandbox
```

---

## System Architecture

```mermaid
flowchart TD
    subgraph Engine_Core ["Engine Core & Timestep"]
        WINDOW["Window & Input (GLFW)"]
        TIMESTEP["Fixed Timestep Accumulator\n(dt = 16.66 ms)"]
        PROFILER["Frame Profiler (CPU / FPS History)"]
    end

    subgraph Memory_Layer ["SoA Memory Pool (alignas(64))"]
        POOL["ParticlePool (131,072 capacity)\npositions | prevPositions | velocities | colors | lifetimes | radii"]
    end

    subgraph Physics_Pipeline ["Physics & Broad-Phase Collisions"]
        EMITTER["Emitter & Burst Spawner"]
        INTEGRATOR["Symplectic Euler Integrator\n(Gravity, Drag, Vortex, Bounds)"]
        SPATIAL["Flat Spatial Hash Grid\n(65,536 buckets, 3x3x3 neighbor query)"]
    end

    subgraph Graphics_Pipeline ["OpenGL 4.5 Instanced Pipeline"]
        VAO_VBO["Quad VBO (Divisor 0) + Instance VBO (Divisor 1)"]
        SHADERS["GLSL 450 Shaders (particle.vert / particle.frag)"]
        OPENGL_DRAW["glDrawArraysInstanced"]
    end

    subgraph UI_Layer ["Interactive Overlay"]
        IMGUI["Dear ImGui Controls & Metrics"]
    end

    WINDOW --> TIMESTEP
    TIMESTEP -- "Fixed dt" --> EMITTER
    EMITTER --> POOL
    TIMESTEP -- "Fixed dt" --> INTEGRATOR
    INTEGRATOR --> POOL
    POOL --> SPATIAL
    SPATIAL -- "Collision Impulses" --> POOL

    TIMESTEP -- "Interpolated alpha" --> VAO_VBO
    POOL -- "glBufferSubData" --> VAO_VBO
    VAO_VBO --> SHADERS --> OPENGL_DRAW
    IMGUI --> INTEGRATOR
    PROFILER -.-> IMGUI
```

---

## Benchmark Summary

Measured on Ubuntu 22.04 (GCC 11.4.0, `-O3`, single-threaded CPU physics step):
* **50,000 active particles** with full 3D `SpatialHashGrid` broad-phase + collision resolution: **`15.50 ms` average step** (`604,477` candidate pair checks vs. `~1.25 × 10^9` brute-force checks).

### Repository Layout

```text
particle-physics-engine/
├── CMakeLists.txt
├── assets/
│   └── shaders/
│       ├── particle.vert
│       └── particle.frag
├── src/
│   ├── main.cpp
│   ├── core/        # Timer.hpp, Profiler.hpp
│   ├── math/        # Vec3, Vec4, Mat4
│   ├── memory/      # ParticlePool.hpp (SoA)
│   ├── physics/     # PhysicsWorld, SpatialHashGrid
│   ├── renderer/    # GlLoader, Shader, ParticleRenderer
│   └── ui/          # GuiLayer (Dear ImGui)
├── tests/
│   └── test_physics.cpp
└── benchmarks/
    └── bench_spatial_hash.cpp
```
