#pragma once
#include <glm/vec3.hpp>

class Transformation
{
public:
	Transformation();

	void translate(const glm::vec3& v);                 
	void scale(const glm::vec3& v);                          
	void rotate(float angleDegrees, const glm::vec3& axis);    

	const glm::vec3& getTranslation() const { return translation; }
	const glm::vec3& getScale() const { return scaling; }
	const glm::vec3& getRotation() const { return rotation; }

private:
	glm::vec3 translation;
	glm::vec3 scaling;
	glm::vec3 rotation; 
};