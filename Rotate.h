#pragma once
#include "Transformation.h"
#include <glm/vec3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

class Rotate : public Transformation
{
public:
	Rotate(float angle, const glm::vec3& axis) : angle(angle), axis(axis) {}
	glm::mat4 getMatrix() const override { return glm::rotate(glm::mat4(1.0f),glm::radians(angle), axis); }   // glm::rotate
private:
	float angle;
	glm::vec3 axis;
};
	
