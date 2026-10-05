#pragma once
#include <glad/gl.h>


class Shader
{
public:
	Shader(GLenum type, const char* file);
	~Shader();

	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;

	GLuint getId() const { return id; }

private:
	GLuint id;
};
