#pragma once
#include <cmath>
#include <GLFW/glfw3.h>
#include "Transformation.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/matrix_transform.hpp>

class LineMove : public Transformation
{
public:
	LineMove(const glm::vec3& a, const glm::vec3& b, float speed)
		: a(a), b(b), speed(speed), startTime(static_cast<float>(glfwGetTime())) {
	}

	glm::mat4 getMatrix() const override
	{
		float length = glm::length(b - a);
		if (length < 0.0001f)
			return glm::translate(glm::mat4(1.0f), a);

		float s = (static_cast<float>(glfwGetTime()) - startTime) * speed / length;
		float t = std::fmod(s, 2.0f);
		if (t > 1.0f)
			t = 2.0f - t;

		glm::vec3 p = a + t * (b - a);     
		return glm::translate(glm::mat4(1.0f), p);
	}

private:
	glm::vec3 a;
	glm::vec3 b;
	float speed;
	float startTime;
};