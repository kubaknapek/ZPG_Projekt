#include "InstancedObject.h"
#include "Material.h"

InstancedObject::InstancedObject(const float* vertices, std::size_t bytes,
	const std::vector<glm::vec3>& positions, ShaderProgram* program, Material* material)
	: DrawableObject(nullptr, program, nullptr), program(program), material(material)
{
	vertexCount = (GLsizei)(bytes / (6 * sizeof(float)));
	instanceCount = (GLsizei)positions.size();

	glGenVertexArrays(1, &vao);
	glGenBuffers(1, &vbo1);
	glGenBuffers(1, &vbo2);
	glBindVertexArray(vao);


	glBindBuffer(GL_ARRAY_BUFFER, vbo1);
	glBufferData(GL_ARRAY_BUFFER, bytes, vertices, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

	
	glBindBuffer(GL_ARRAY_BUFFER, vbo2);
	glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(glm::vec3), positions.data(), GL_STATIC_DRAW);
	
	glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(3);
	
	glVertexAttribDivisor(3, 1);

	glBindVertexArray(0);
}

InstancedObject::~InstancedObject()
{
	glDeleteBuffers(1, &vbo1);
	glDeleteBuffers(1, &vbo2);
	glDeleteVertexArrays(1, &vao);
}

void InstancedObject::draw()
{
	if (!program->setShaderProgram())
		return;

	if (material)
		material->apply(program);

	glBindVertexArray(vao);
	glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, instanceCount);  
	glBindVertexArray(0);
}
