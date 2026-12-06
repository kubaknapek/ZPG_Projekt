#include "Scene.h"
#include "DrawableObject.h"
#include "Rotate.h"
#include "Translate.h"
#include "Scale.h"
#include "TransformComposite.h"


Scene::Scene() {}

Scene::~Scene()
{
	for (DrawableObject* o : objects)
		delete o;
	for (auto& d : decorations)
		delete d.second;
}

void Scene::addObject(DrawableObject* object)
{

	int id = nextID;
	for (int i = 0; i < 255; i++)
	{
		if (id > 255) id = 1;
		if (findByID(id) == nullptr) break;
		id++;
	}
	if (id > 255) id = 255;
	object->setID(id);
	nextID = id + 1;
	objects.push_back(object);
}

void Scene::addDecoration(int group, DrawableObject* object)
{
	object->setID(0);
	decorations.push_back(std::make_pair(group, object));
}

void Scene::clearDecorations(int group)
{
	for (std::size_t i = 0; i < decorations.size(); )
	{
		if (decorations[i].first == group)
		{
			delete decorations[i].second;
			decorations.erase(decorations.begin() + i);
		}
		else
			i++;
	}
}

void Scene::draw()
{
	for (DrawableObject* o : objects) {
		glStencilFunc(GL_ALWAYS, o->getID(), 0xFF);
		o->draw();
	}

	glStencilFunc(GL_ALWAYS, 0, 0xFF);   
	for (auto& d : decorations)
		d.second->draw();
}

void Scene::addSignature(Model* loginModel, ShaderProgram* yellowProgram)
{
	TransformComposite* t = new TransformComposite();
	t->add(new Translate(glm::vec3(-0.8f, 0.88f, -0.5f)));
	t->add(new Rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f)));
	t->add(new Scale(glm::vec3(0.1f)));
	addObject(new DrawableObject(loginModel, yellowProgram, t));
}

DrawableObject* Scene::findByID(int id)
{
	for (DrawableObject* o : objects)
		if (o->getID() == id)
			return o;
	return nullptr;
}

void Scene::removeByID(int id)
{
	for (std::size_t i = 0; i < objects.size(); i++)
	{
		if (objects[i]->getID() == id)
		{
			objects.erase(objects.begin() + i);
			return;
		}
	}
}