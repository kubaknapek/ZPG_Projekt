#include "DrawableObject.h"
#include "Material.h"
#include "Texture.h"

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, Transformation* transformation,
	Material* material, Texture* texture)
	: model(model), shaderProgram(shaderProgram), transformation(transformation), material(material), texture(texture)
{
}

DrawableObject::~DrawableObject()
{
	delete transformation;
}

void DrawableObject::draw()
{
	if (!shaderProgram->setShaderProgram())
		return;

	if (material) {
		material->apply(shaderProgram);
	}

	if (texture)
	{
		texture->bind();
		shaderProgram->setUniform("textureUnitID", (int)texture->getUnit());
	}

	shaderProgram->setUniform("modelMatrix", transformation->getMatrix());
	model->draw();
}

