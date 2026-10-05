#pragma once
#include "Model.h"
#include "ShaderProgram.h"
#include "Transformation.h"


class DrawableObject
{
public:
	
	DrawableObject(Model* model, ShaderProgram* shaderProgram, Transformation* transformation);
	~DrawableObject();

	void draw();

private:
	Model* model;
	ShaderProgram* shaderProgram;
	Transformation* transformation;
};