#pragma once
#include "Transformation.h"
#include <glm/vec3.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Translate : public Transformation
{
public:
	Translate(const glm::vec3& v) : v(v) {}

	glm::mat4 getMatrix() const override
	{
		return glm::translate(glm::mat4(1.0f), v);
	}

private:
	glm::vec3 v;
};