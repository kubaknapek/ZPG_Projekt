#include "Camera.h"
#include "ShaderProgram.h"

#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

Camera::Camera()
	: eye(0.0f, 0.0f, 3.0f), target(0.0f, 0.0f, -1.0f), up(0.0f, 1.0f, 0.0f),
	alpha(glm::radians(90.0f)), fi(glm::radians(-90.0f)),
	fov(60.0f), aspectRatio(4.0f / 3.0f), nearPlane(0.1f), farPlane(50.0f),
	speed(2.0f)
{
}

glm::mat4 Camera::getCamera()
{
	return glm::lookAt(eye, eye + target, up);
}

glm::mat4 Camera::getProjection()
{
	return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

void Camera::toFront(float deltaTime)
{
	eye += glm::normalize(target) * speed * deltaTime;
	notify();
}

void Camera::toBack(float deltaTime)
{
	eye -= glm::normalize(target) * speed * deltaTime;
	notify();
}

void Camera::toLeft(float deltaTime)
{
	eye -= glm::normalize(glm::cross(target, up)) * speed * deltaTime;
	notify();
}

void Camera::toRight(float deltaTime)
{
	eye += glm::normalize(glm::cross(target, up)) * speed * deltaTime;
	notify();
}

void Camera::rotate(float dFi, float dAlpha)
{
	fi += dFi;
	alpha += dAlpha;

	const float alphaMin = glm::radians(1.0f);
	const float alphaMax = glm::radians(179.0f);
	if (alpha < alphaMin) alpha = alphaMin;
	if (alpha > alphaMax) alpha = alphaMax;

	updateTarget();
	notify();
}

void Camera::setAspectRatio(float newAspectRatio)
{
	aspectRatio = newAspectRatio;
	notify();
}

void Camera::updateTarget()
{
	target.x = sin(alpha) * cos(fi);
	target.y = cos(alpha);
	target.z = sin(alpha) * sin(fi);
}

void Camera::addObserver(ShaderProgram* shaderProgram)
{
	observers.push_back(shaderProgram);
	shaderProgram->update();   
}

void Camera::notify()
{
	for (ShaderProgram* o : observers)
		o->update();
}