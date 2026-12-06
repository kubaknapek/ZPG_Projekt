#include "Light.h"
#include "ShaderProgram.h"

Light::Light(const glm::vec3& position, const glm::vec3& diffuse, const glm::vec3& specular)
	: type(POINT), position(position), direction(0.0f, -1.0f, 0.0f), diffuse(diffuse), specular(specular)
{
}

Light::Light(Type type, const glm::vec3& position, const glm::vec3& direction,
	const glm::vec3& diffuse, const glm::vec3& specular)
	: type(type), position(position), direction(direction), diffuse(diffuse), specular(specular)
{
}

void Light::setPosition(const glm::vec3& newPosition)
{
	position = newPosition;
	notify();
}

void Light::setDirection(const glm::vec3& newDirection)
{
	direction = newDirection;
	notify();
}

void Light::addObserver(ShaderProgram* shaderProgram)
{
	observers.push_back(shaderProgram);
	shaderProgram->updateLight();
}

void Light::notify()
{
	for (ShaderProgram* o : observers)
		o->updateLight();
}