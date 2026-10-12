#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 modelMatrix;
out vec3 vertexNormal;

void main()
{
	vertexNormal = normal;
	gl_Position = modelMatrix * vec4(position, 1.0);
}