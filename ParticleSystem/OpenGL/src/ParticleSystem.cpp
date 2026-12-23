#include "ParticleSystem.h"

#include <cstddef>
#include <GL/glew.h>

#include "Random.h"

std::vector<Particle> ParticleSystem::particles(400);
GLuint ParticleSystem::buffer = 0;
GLuint ParticleSystem::vertexArray = 0;

void ParticleSystem::Emit()
{
	for (size_t i = 0; i < particles.size(); i++) {
		glm::vec3 vel(Random::Float(), Random::Float(), Random::Float());
		vel = glm::normalize(vel) * 0.05f;
		glm::vec3 pos(Random::Float(), Random::Float(), Random::Float());
		particles[i] = { pos, vel, 1200. };
	}
}

void ParticleSystem::Update(double deltaTime)
{
	for (size_t i = 0; i < particles.size(); ++i)
	{
		Particle& particle = particles[i];
		if (particle.lifetime <= 0.) continue;

		particle.position += particle.velocity * (float)deltaTime;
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
	}

	// All particles are uploaded and drawn in a single call
	glBindVertexArray(vertexArray);
	glBindBuffer(GL_ARRAY_BUFFER, buffer);
	glBufferData(GL_ARRAY_BUFFER, particles.size() * sizeof(Particle), particles.data(), GL_STREAM_DRAW);
	glDrawArrays(GL_POINTS, 0, (GLsizei)particles.size());
}
