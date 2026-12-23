#shader vertex
#version 330 core

layout(location = 0) in vec3 position;

uniform mat4 mViewProj;

void main()
{
	gl_Position = mViewProj * vec4(position, 1.0);
}


#shader fragment
#version 330 core

out vec4 color;

void main()
{
	color = vec4(1.0, 0.45, 0.1, 1.0);
}

