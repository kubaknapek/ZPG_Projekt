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

	shaderProgram->setUniform("modelMatrix", transformation->getMatrix());
	model->draw();
}

