#pragma once
#include <vector>
#include "DrawableObject.h"
#include "Model.h"

class Scene
{
public:
	Scene();
	~Scene();

	void addObject(DrawableObject* object);
	void draw();
	void addSignature(Model* loginModel, ShaderProgram* yellowProgram);
	DrawableObject* findByID(int id);
	void removeByID(int id);

private:
	std::vector<DrawableObject*> objects;
	int nextID = 1;
};