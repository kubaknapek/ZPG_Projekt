#include "Transformation.h"
#include <glm/trigonometric.hpp>

Transformation::Transformation()
	: translation(0.0f), scaling(1.0f), rotation(0.0f)
{
}

void Transformation::translate(const glm::vec3& v)
{
	translation += v;
}

void Transformation::scale(const glm::vec3& v)
{
	scaling *= v;
}

void Transformation::rotate(float angleDegrees, const glm::vec3& axis)
{
	rotation += glm::radians(angleDegrees) * axis;
}