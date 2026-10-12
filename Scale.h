#pragma once
#include "Transformation.h"
#include <glm/vec3.hpp>
#include <glm/gtc/matrix_transform.hpp>


class Scale : public Transformation
{
public:
	Scale(const glm::vec3& s) : v(s) {}
	glm::mat4 getMatrix() const override { return glm::scale(glm::mat4(1.0f), v); }   // glm::scale
private:
	glm::vec3 v;
};