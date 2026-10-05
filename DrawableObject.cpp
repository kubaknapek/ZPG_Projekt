#include "DrawableObject.h"

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, Transformation* transformation)
	: model(model), shaderProgram(shaderProgram), transformation(transformation)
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

	shaderProgram->setUniform("translation", transformation->getTranslation());
	shaderProgram->setUniform("scaling", transformation->getScale());
	shaderProgram->setUniform("rotation", transformation->getRotation());
	//shaderProgram->setUniform("neexistuje", 1.0f);
	model->draw();
}

