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
}

void Scene::addObject(DrawableObject* object)
{
	
	object->setID(nextID++);
	objects.push_back(object);
}

void Scene::draw()
{
	for (DrawableObject* o : objects) {
		glStencilFunc(GL_ALWAYS, o->getID(), 0xFF);
		o->draw();
	}
		
}

void Scene::addSignature(Model* loginModel, ShaderProgram* yellowProgram)
{
	TransformComposite* t = new TransformComposite();
	t->add(new Translate(glm::vec3(-0.8f, 0.88f, -0.5f)));
	t->add(new Rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f)));
	t->add(new Scale(glm::vec3(0.15f)));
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