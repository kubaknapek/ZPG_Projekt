#pragma once
#include <set>
#include <string>
#include <glad/gl.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include "Shader.h"
#include <vector>
class Camera;  
class Light;

class ShaderProgram
{
public:
	ShaderProgram(Shader* vertexShader, Shader* fragmentShader, Camera* camera);
	~ShaderProgram();

	ShaderProgram(const ShaderProgram&) = delete;
	ShaderProgram& operator=(const ShaderProgram&) = delete;

	bool setShaderProgram();
	void update();

	void setLight(Light* light);
	void updateLight();
	void addLight(Light* light);
	void setUniform(const char* name, const glm::vec4& value);
	void setUniform(const char* name, int value);
	void setUniform(const char* name, float value);
	void setUniform(const char* name, const glm::vec3& value);
	void setUniform(const char* name, const glm::mat4& value);


private:
	GLint getUniformLocation(const char* name);
	GLuint id;
	bool linked;
	Shader* vertexShader;
	Shader* fragmentShader;
	Camera* camera;
	std::set<std::string> warned;
	Light* light = nullptr;
	std::vector<Light*> lights;
};