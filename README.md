# OpenGL particle system

A small particle system in C++ and OpenGL 3.3, started as a semester project for a computer graphics course in 2022. The goal was to render fire. The project stops at the foundation: 400 moving particles drawn as points, seen through an orbiting camera.

![Particles](docs/particles.png)

## What is implemented

- Particles with position, velocity and lifetime, updated every frame and drawn in a single call
- Orbit camera (`W` `A` `S` `D`)
- Loader that reads the vertex and fragment shader from one file

Not implemented: continuous emission, particles dying and respawning, and the fire look itself (textures, blending, colour over lifetime).

## Building

**Linux or macOS** (CMake; needs GLFW and GLEW, on Debian/Ubuntu `libglfw3-dev libglew-dev`):

```bash
cmake -S ParticleSystem -B build && cmake --build build
```

```bash
cd build && ./particles
```

**Windows:** open `ParticleSystem/OpenGL.sln` in Visual Studio and build the x86 configuration. The libraries are included in `ParticleSystem/Dependencies`.
