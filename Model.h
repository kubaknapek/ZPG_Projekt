#pragma once
#include <glad/gl.h>

class Model
{
public:
	
	Model(const float* data, GLsizeiptr sizeInBytes, bool withColors = false, bool withUV = false);
	~Model();

	Model(const Model&) = delete;
	Model& operator=(const Model&) = delete;

	void draw();

private:
	GLuint vbo;
	GLuint vao;
	GLsizei count;
};