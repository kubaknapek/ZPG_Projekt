#pragma once
#include <glm/vec3.hpp>

class ShaderProgram;

class Material
{
public:
	Material(const glm::vec3& ambient, const glm::vec3& diffuse,
		const glm::vec3& specular, float shininess);

	void apply(ShaderProgram* shaderProgram) const;

private:
	glm::vec3 ambient;
	glm::vec3 diffuse;
	glm::vec3 specular;
	float shininess;
};
