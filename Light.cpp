#include "Light.h"
#include "ShaderProgram.h"

Light::Light(const glm::vec3& position) : position(position)
{
}
void Light::setPosition(const glm::vec3& position)
{
	this->position = position;
	notify();
}
glm::vec3 Light::getPosition() const
{
	return position;
}

void Light::addObserver(ShaderProgram *shaderProgram)
{
	observers.push_back(shaderProgram);
	shaderProgram->updateLight();
	
}

void Light::notify()
{
	for (auto observer : observers)
	{
		observer->updateLight();
	}
}
