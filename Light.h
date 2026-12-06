#pragma once
#include <vector>
#include <glm/glm.hpp>

class ShaderProgram;

class Light
{
public:
	enum Type { POINT = 0, DIRECTIONAL = 1, SPOT = 2 };

	Light(const glm::vec3& position,
		const glm::vec3& diffuse = glm::vec3(1.0f),
		const glm::vec3& specular = glm::vec3(1.0f));

	
	Light(Type type, const glm::vec3& position, const glm::vec3& direction,
		const glm::vec3& diffuse, const glm::vec3& specular);

	Type getType() const { 
		return type; 
	}
	glm::vec3 getPosition() const {
		return position;
	}

	glm::vec3 getDirection() const {
		return direction;
	}

	glm::vec3 getDiffuse() const { 
		return diffuse; 
	}

	glm::vec3 getSpecular() const {
		return specular;
	}

	float getCutoff() const {
		return cutoff; 
	
	}
	void setCutoff(float angleDegrees) { 
		cutoff = cos(glm::radians(angleDegrees));
	}
	void setPosition(const glm::vec3& newPosition);

	void setDirection(const glm::vec3& newDirection);

	void addObserver(ShaderProgram* shaderProgram);

	void setDiffuse(const glm::vec3& d) { 
		diffuse = d;  notify(); 
	}
	void setSpecular(const glm::vec3& s) { 
		specular = s; notify(); 
	}

	float getInnerCutoff() const { 
		return innerCutoff; 
	
	}

	void setCone(float innerDegrees, float outerDegrees)
	{
		innerCutoff = cos(glm::radians(innerDegrees));
		cutoff = cos(glm::radians(outerDegrees));
	}

private:
	void notify();

	Type type;
	glm::vec3 position;
	glm::vec3 direction;
	glm::vec3 diffuse;
	glm::vec3 specular;
	std::vector<ShaderProgram*> observers;
	float cutoff = 0.9f;
	float innerCutoff = 0.95f;
};