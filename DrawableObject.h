#pragma once
#include "Model.h"
#include "ShaderProgram.h"
#include "Transformation.h"

class Material;
class Texture;

class DrawableObject
{
public:

	DrawableObject(Model* model, ShaderProgram* shaderProgram, Transformation* transformation, Material* material = nullptr, Texture* texture = nullptr);
	virtual ~DrawableObject();

	virtual void draw();
	void setID(int newID) { id = newID; }
	int getID() const { return id; }

private:
	Model* model;
	ShaderProgram* shaderProgram;
	Transformation* transformation;
	Material* material;
	Texture* texture;
	int id = 0;
};