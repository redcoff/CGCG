#pragma once
#include <glm.hpp>
#include <vector>
#include <GL/glew.h>

struct Particle
{
	glm::vec3 position;
	glm::vec3 velocity;
	float lifetime;    // seconds left, dead when <= 0
	float maxLifetime; // seconds given at birth
	float size;        // diameter in world units
	float seed;        // random number that makes every particle look different

	Particle() : position(0.f), velocity(0.f), lifetime(0.f), maxLifetime(1.f), size(0.f), seed(0.f) {}
};

class ParticleSystem
{
private:
	static std::vector<Particle> particles;
	static size_t pidx;
	static float emitDebt;
	static float time;
	static GLuint buffer;
	static GLuint vertexArray;

	static void Emit();

public:
	static void Update(double);
	static void Draw();
};
