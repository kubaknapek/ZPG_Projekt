#include "ShaderProgram.h"
#include "Camera.h"

#include <iostream>
#include <stdlib.h>
#include <glm/gtc/type_ptr.hpp>
#include "Light.h"

ShaderProgram::ShaderProgram(Shader* vertexShader, Shader* fragmentShader, Camera* camera)
	: id(0), linked(false), vertexShader(vertexShader), fragmentShader(fragmentShader), camera(camera)
{
	id = glCreateProgram();
	glAttachShader(id, vertexShader->getId());
	glAttachShader(id, fragmentShader->getId());
	glLinkProgram(id);

	GLint success;
	glGetProgramiv(id, GL_LINK_STATUS, &success);
	if (!success)
	{
		char infoLog[1024];
		glGetProgramInfoLog(id, sizeof(infoLog), nullptr, infoLog);
		std::cout << "Program link failed:\n" << infoLog << std::endl;
		std::cin.get();
		exit(1);
	}
	linked = true;

	if (camera)
		camera->addObserver(this);   
}

ShaderProgram::~ShaderProgram()
{
	glDeleteProgram(id);
}

bool ShaderProgram::setShaderProgram()
{
	if (!linked)
		return false;
	glUseProgram(id);
	return true;
}

void ShaderProgram::update()
{
	if (!camera)
		return;
	setShaderProgram();  
	setUniform("viewMatrix", camera->getCamera());
	setUniform("projectionMatrix", camera->getProjection());
}

GLint ShaderProgram::getUniformLocation(const char* name)
{
	GLint location = glGetUniformLocation(id, name);
	if (location == -1)
	{

		if (warned.insert(name).second)
			std::cout << "Uniform '" << name << "' nebyla v shader programu nalezena (location = -1)." << std::endl;
	}
	return location;
}

void ShaderProgram::setUniform(const char* name, int value)
{
	GLint location = getUniformLocation(name);
	if (location == -1)
		return;
	glUniform1i(location, value);
}

void ShaderProgram::setUniform(const char* name, float value)
{
	GLint location = getUniformLocation(name);
	if (location == -1)
		return;
	glUniform1f(location, value);
}

void ShaderProgram::setUniform(const char* name, const glm::vec3& value)
{
	GLint location = getUniformLocation(name);
	if (location == -1)
		return;
	glUniform3f(location, value.x, value.y, value.z);
}
void ShaderProgram::setUniform(const char* name, const glm::mat4& value)
{
	GLint location = getUniformLocation(name);
	if (location == -1)
		return;
	glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
}

void ShaderProgram::setLight(Light* l)
{
	light = l;
	light->addObserver(this);
}

void ShaderProgram::updateLight()
{
	if (!light)
		return;
	setShaderProgram();
	setUniform("lightPosition", light->getPosition());
}