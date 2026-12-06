#pragma once
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <vector>

class ShaderProgram;  

class Camera
{
public:
	Camera();

	glm::mat4 getCamera();      
	glm::mat4 getProjection();  
	glm::vec3 getPosition() const { return eye; }

	void toFront(float deltaTime);   
	void toBack(float deltaTime);   
	void toLeft(float deltaTime);  
	void toRight(float deltaTime);  

	void rotate(float dFi, float dAlpha);  
	void setAspectRatio(float newAspectRatio);
	glm::vec3 getEye() const { return eye; }
	glm::vec3 getTarget() const { return target; }
	void addObserver(ShaderProgram* shaderProgram);  

private:
	void notify();         
	void updateTarget();

	glm::vec3 eye;     
	glm::vec3 target;  
	glm::vec3 up;    
	// left and right
	float alpha;     
	// up and down
	float fi;        

	float fov;
	float aspectRatio;
	float nearPlane;
	float farPlane;

	std::vector<ShaderProgram*> observers;  
	float speed;       
};