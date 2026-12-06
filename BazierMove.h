#pragma once
#include <vector>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Transformation.h"


class BazierMove : public Transformation
{
public:
	
	BazierMove(const std::vector<glm::vec3>& points, float speed, bool orient = false)
		: points(points), speed(speed), orient(orient), startTime(glfwGetTime()) {
	}


	int getSegmentCount() const
	{
		return ((int)points.size() - 1) / 3;
	}


	void setPoint(int i, const glm::vec3& p)
	{
		if (i >= 0 && i < (int)points.size()) points[i] = p;
	}


	void setPoints(const std::vector<glm::vec3>& p)
	{
		points = p;
	}

	
	glm::vec3 getPoint(float t) const
	{
		int n = getSegmentCount();
		if (n < 1) return glm::vec3(0.0f);

		int seg;
		float local;
		findSegment(t, seg, local);

		// Bernsteinovych polynomu
		glm::mat4 A = glm::mat4(glm::vec4(-1.0, 3.0, -3.0, 1.0),
			glm::vec4(3.0, -6.0, 3.0, 0),
			glm::vec4(-3.0, 3.0, 0, 0),
			glm::vec4(1, 0, 0, 0));

		
		glm::mat4x3 B = glm::mat4x3(points[3 * seg], points[3 * seg + 1],
			points[3 * seg + 2], points[3 * seg + 3]);

		glm::vec4 parameters = glm::vec4(local * local * local, local * local, local, 1.0f);

		return parameters * A * glm::transpose(B);
	}

	
	// P'(t) = 3(1-t)^2 (P1-P0) + 6(1-t)t (P2-P1) + 3t^2 (P3-P2)
	glm::vec3 getTangent(float t) const
	{
		int n = getSegmentCount();
		if (n < 1) return glm::vec3(0.0f);

		int seg;
		float local;
		findSegment(t, seg, local);

		glm::vec3 P0 = points[3 * seg];
		glm::vec3 P1 = points[3 * seg + 1];
		glm::vec3 P2 = points[3 * seg + 2];
		glm::vec3 P3 = points[3 * seg + 3];

		float u = 1.0f - local;

		return 3.0f * u * u * (P1 - P0)
			+ 6.0f * u * local * (P2 - P1)
			+ 3.0f * local * local * (P3 - P2);
	}

	
	glm::mat4 getMatrix() const override
	{
		int n = getSegmentCount();
		if (n < 1) return glm::mat4(1.0f);

		
		float s = (float)(glfwGetTime() - startTime) * speed;
		float t = std::fmod(s, 2.0f * n);          
		bool backwards = false;
		if (t > n)
		{
			t = 2.0f * n - t;                           
			backwards = true;
		}

		glm::mat4 m = glm::translate(glm::mat4(1.0f), getPoint(t));

	
		if (orient)
		{
			glm::vec3 d = getTangent(t);
			if (backwards) d = -d;                    
			float angle = std::atan2(d.x, d.z);         
			m = glm::rotate(m, angle, glm::vec3(0.0f, 1.0f, 0.0f));
		}
		return m;
	}

private:
	
	void findSegment(float t, int& seg, float& local) const
	{
		int n = getSegmentCount();
		seg = (int)t;
		if (seg >= n) seg = n - 1;      
		local = t - seg;
	}

	std::vector<glm::vec3> points;
	float speed;
	bool orient;
	double startTime;
};