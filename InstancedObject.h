#pragma once
#include <vector>
#include <cstddef>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include "DrawableObject.h"

class Material;


class InstancedObject : public DrawableObject
{
public:
	
	InstancedObject(const float* vertices, std::size_t bytes,
		const std::vector<glm::vec3>& positions, ShaderProgram* program,
		Material* material = nullptr);
	~InstancedObject();

	void draw() override;

private:
	ShaderProgram* program;
	Material* material;
	GLuint vao = 0;
	GLuint vbo1 = 0;     
	GLuint vbo2 = 0;     
	GLsizei vertexCount = 0;
	GLsizei instanceCount = 0;
};
