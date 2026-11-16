#pragma once
#include <vector>
#include <glm/vec3.hpp>

class ShaderProgram;

class Light
{

public:
	Light(const glm::vec3& positon);
	glm::vec3 getPosition() const;
	void setPosition(const glm::vec3& position);
	void addObserver(ShaderProgram* shaderProgram);
	void notify();
private:
	glm::vec3 position;
	std::vector<ShaderProgram*> observers;
};