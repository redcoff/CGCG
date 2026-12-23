#shader vertex
#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec4 life; // lifetime left, lifetime at birth, size, seed

uniform mat4 mViewProj;
uniform float viewportHeight;

out float age; // 0 = just born, 1 = dead
out float seed;
flat out float ember;

void main()
{
	age = 1.0 - life.x / life.y;
	seed = life.w;
	ember = life.z < 0.05 ? 1.0 : 0.0;

	if (life.x <= 0.0)
	{
		// Dead: move it outside of the view
		gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
		gl_PointSize = 1.0;
		return;
	}

	gl_Position = mViewProj * vec4(position, 1.0);

	// Flames grow quickly after birth and shrink towards the tip
	float scale = ember > 0.5 ? 1.0 : smoothstep(0.0, 0.15, age) * mix(1.0, 0.45, age);
	// 1.43 = 1 / tan(fov / 2) for the 70 degree camera
	gl_PointSize = max(life.z * scale * 1.43 * 0.5 * viewportHeight / gl_Position.w, 1.0);
}


#shader fragment
#version 330 core

in float age;
in float seed;
flat in float ember;

out vec4 color;

float hash(vec2 p)
{
	return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
}

float noise(vec2 p)
{
	vec2 i = floor(p);
	vec2 f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	return mix(mix(hash(i), hash(i + vec2(1.0, 0.0)), f.x),
	           mix(hash(i + vec2(0.0, 1.0)), hash(i + vec2(1.0, 1.0)), f.x), f.y);
}

// Colour of the flame as it cools down
vec3 fireColor(float t)
{
	vec3 yellow = vec3(1.0, 0.62, 0.20);
	vec3 orange = vec3(1.0, 0.36, 0.06);
	vec3 red = vec3(0.65, 0.07, 0.01);
	return t < 0.4 ? mix(yellow, orange, t / 0.4) : mix(orange, red, (t - 0.4) / 0.6);
}

void main()
{
	vec2 uv = gl_PointCoord * 2.0 - 1.0;
	float disc = max(1.0 - dot(uv, uv), 0.0);

	if (ember > 0.5)
	{
		color = vec4(vec3(1.0, 0.55, 0.15) * disc * (1.0 - age), 1.0);
		return;
	}

	// Noise eats the particle away from the edges as it ages
	vec2 p = uv * 1.6 + seed * 100.0;
	float n = 0.65 * noise(p + vec2(0.0, age * 3.0)) + 0.35 * noise(p * 2.7);
	float shape = smoothstep(0.2 + 0.3 * age, 0.9, disc * (0.3 + 1.2 * n));

	float strength = 0.13 * smoothstep(0.0, 0.1, age) * (1.0 - age * age);
	color = vec4(fireColor(age) * shape * strength, 1.0);
}
