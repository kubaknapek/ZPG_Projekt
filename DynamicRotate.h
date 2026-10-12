#pragma once
#include <GLFW/glfw3.h>
#include "Transformation.h"
#include <glm/vec3.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/matrix_transform.hpp>

class DynamicRotate : public Transformation
{
public:
	DynamicRotate(float speedInAngles, const glm::vec3& axis)
		: speedInAngles(speedInAngles), axis(axis) {
	}

	glm::mat4 getMatrix() const override
	{	
		float angle = speedInAngles * static_cast<float>(glfwGetTime());
		return glm::rotate(glm::mat4(1.0f), glm::radians(angle), axis);
	}

private:
	float speedInAngles;
	glm::vec3 axis;
};