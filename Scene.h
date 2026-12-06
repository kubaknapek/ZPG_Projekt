#pragma once
#include <vector>
#include <utility>
#include "DrawableObject.h"
#include "Model.h"

class Scene
{
public:
	Scene();
	~Scene();

	void addObject(DrawableObject* object);
	void addDecoration(int group, DrawableObject* object);   
	void clearDecorations(int group);
	void draw();
	void addSignature(Model* loginModel, ShaderProgram* yellowProgram);
	DrawableObject* findByID(int id);
	void removeByID(int id);

private:
	std::vector<DrawableObject*> objects;
	std::vector<std::pair<int, DrawableObject*>> decorations;  
	int nextID = 1;
};