# Particle fire in OpenGL

A real-time fire made of particles, written in C++ and OpenGL 3.3.

![Fire](docs/fire.gif)

I started it in 2022 as a semester project for a computer graphics course: the particle system, the shader loader and the orbiting camera. The fire effect was added in 2026 with the help of Claude Code.

## How it works

- About 1,100 particles are born every second in a disc at the base of the fire. Each lives up to two seconds, then its slot in the pool is reused.
- Hot air pushes the particles up and pulls them towards the axis. Travelling sine waves add turbulence, so neighbouring particles move together as tongues of flame.
- Each particle is a point sprite. The fragment shader cuts it into a ragged shape with procedural noise and shifts its colour from yellow through orange to red as it ages.
- Additive blending makes overlapping flames brighter, so the particles need no sorting.
- A few particles become small sparks that fly higher.

The simulation is in [`ParticleSystem.cpp`](ParticleSystem/OpenGL/src/ParticleSystem.cpp) and the look in [`Basic.shader`](ParticleSystem/OpenGL/res/shaders/Basic.shader).

Controls: `W` `A` `S` `D` turn the camera around the fire.

## Building

**Linux or macOS** (CMake; needs GLFW and GLEW, on Debian/Ubuntu `libglfw3-dev libglew-dev`):

```bash
cmake -S ParticleSystem -B build && cmake --build build
```

```bash
cd build && ./particles
```

**Windows:** open `ParticleSystem/OpenGL.sln` in Visual Studio and build the x86 configuration. The libraries are included in `ParticleSystem/Dependencies`.
