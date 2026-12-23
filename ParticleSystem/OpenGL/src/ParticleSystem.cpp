#include "ParticleSystem.h"

#include <cmath>
#include <cstddef>

#include "Random.h"

namespace
{
	const float EmitRate = 1100.f;     // particles per second
	const float EmberChance = 0.03f;   // share of particles that are small flying sparks
	const float FireRadius = 0.30f;
	const float FireBottom = -0.62f;

	float RandomRange(float from, float to)
	{
		return from + (to - from) * Random::Float();
	}
}

// Large enough for the emission rate times the longest lifetime
std::vector<Particle> ParticleSystem::particles(2000);
size_t ParticleSystem::pidx = 0;
float ParticleSystem::emitDebt = 0.f;
float ParticleSystem::time = 0.f;
GLuint ParticleSystem::buffer = 0;
GLuint ParticleSystem::vertexArray = 0;

// Gives birth to one particle, reusing the oldest slot of the pool
void ParticleSystem::Emit()
{
	Particle& particle = particles[pidx];
	pidx = (pidx + 1) % particles.size();

	const float angle = RandomRange(0.f, 6.2831853f);
	const float radius = FireRadius * Random::Float(); // denser in the middle
	const float edge = radius / FireRadius;
	const bool ember = Random::Float() < EmberChance;

	particle.position = glm::vec3(radius * std::cos(angle), FireBottom + RandomRange(-0.03f, 0.03f), radius * std::sin(angle));
	particle.velocity = glm::vec3(RandomRange(-0.1f, 0.1f), RandomRange(0.5f, 0.9f), RandomRange(-0.1f, 0.1f));
	// Flames in the middle live longer, which makes the fire pointed
	particle.maxLifetime = ember ? RandomRange(1.2f, 2.f) : RandomRange(0.5f, 1.5f) * (1.f - 0.6f * edge);
	particle.lifetime = particle.maxLifetime;
	particle.size = ember ? RandomRange(0.012f, 0.022f) : RandomRange(0.16f, 0.32f);
	particle.seed = Random::Float();
}

void ParticleSystem::Update(double deltaTime)
{
	const float dt = (float)deltaTime;
	time += dt;

	emitDebt += EmitRate * dt;
	for (; emitDebt >= 1.f; emitDebt -= 1.f)
		Emit();

	for (Particle& particle : particles)
	{
		if (particle.lifetime <= 0.f) continue;
		particle.lifetime -= dt;

		const glm::vec3 p = particle.position;
		glm::vec3 force(0.f, 1.1f, 0.f); // hot air rises
		// ...and pulls the surrounding air towards the axis of the fire
		force.x -= 1.8f * p.x;
		force.z -= 1.8f * p.z;
		// Turbulence: waves travelling upwards, so neighbours move together as tongues.
		// It gets stronger with height, the bottom of a fire is calm.
		const float turbulence = 0.4f + 1.2f * (p.y - FireBottom);
		force.x += turbulence * (std::sin(6.f * p.y - 7.f * time + 9.f * p.x) + 0.8f * std::sin(13.f * p.y - 12.f * time + 11.f * p.z));
		force.z += turbulence * (std::cos(5.f * p.y - 6.f * time + 9.f * p.z) + 0.8f * std::cos(11.f * p.y - 10.f * time + 11.f * p.x));

		particle.velocity += force * dt;
		particle.velocity *= std::exp(-0.9f * dt); // air drag
		particle.position += particle.velocity * dt;
	}
}

void ParticleSystem::Draw()
{
	if (buffer == 0)
	{
		glGenVertexArrays(1, &vertexArray);
		glBindVertexArray(vertexArray);
		glGenBuffers(1, &buffer);
		glBindBuffer(GL_ARRAY_BUFFER, buffer);
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, position));
		// lifetime, maxLifetime, size and seed go to the shader as one vec4
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, lifetime));
	}

	// All particles are uploaded and drawn in a single call, the shader hides the dead ones
	glBindVertexArray(vertexArray);
	glBindBuffer(GL_ARRAY_BUFFER, buffer);
	glBufferData(GL_ARRAY_BUFFER, particles.size() * sizeof(Particle), particles.data(), GL_STREAM_DRAW);
	glDrawArrays(GL_POINTS, 0, (GLsizei)particles.size());
}
