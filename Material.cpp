#include "Material.h"
#include "ShaderProgram.h"

Material::Material(const glm::vec3& ambient, const glm::vec3& diffuse,
	const glm::vec3& specular, float shininess)
	: ambient(ambient), diffuse(diffuse), specular(specular), shininess(shininess)
{
}

void Material::apply(ShaderProgram* shaderProgram) const
{
	shaderProgram->setShaderProgram();
	shaderProgram->setUniform("materialAmbient", ambient);
	shaderProgram->setUniform("materialDiffuse", diffuse);
	shaderProgram->setUniform("materialSpecular", specular);
	shaderProgram->setUniform("shininess", shininess);
}