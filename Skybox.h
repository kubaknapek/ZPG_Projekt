#pragma once
#include <glad/gl.h>
#include <string>
#include <vector>

class Model;
class ShaderProgram;
class Camera;

class Skybox
{
public:
	Skybox(Model* model, ShaderProgram* shaderProgram, Camera* camera,
		const std::vector<std::string>& faces, GLuint unit = 4);
	~Skybox();

	void draw();

private:
	Model* model;
	ShaderProgram* shaderProgram;
	Camera* camera;
	GLuint textureId;
	GLuint unit;
};