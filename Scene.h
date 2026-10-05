#pragma once
#include <vector>
#include "DrawableObject.h"

class Scene
{
public:
	Scene();
	~Scene();

	void addObject(DrawableObject* object);
	void draw();

private:
	std::vector<DrawableObject*> objects;
};