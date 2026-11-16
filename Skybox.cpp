#include "Skybox.h"
#include "Model.h"
#include "ShaderProgram.h"
#include "Camera.h"
#include "stb_image.h"
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

Skybox::Skybox(Model* model, ShaderProgram* shaderProgram, Camera* camera,
	const std::vector<std::string>& faces, GLuint unit)
	: model(model), shaderProgram(shaderProgram), camera(camera), textureId(0), unit(unit)
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glGenTextures(1, &textureId);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);

	stbi_set_flip_vertically_on_load(false);
	for (unsigned int i = 0; i < faces.size(); i++)
	{
		int width, height, channels;
		unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &channels, 4);
		if (!data)
		{
			std::cerr << "Chyba nacteni cubemapy: " << faces[i] << std::endl;
			continue;
		}
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA, width, height, 0,
			GL_RGBA, GL_UNSIGNED_BYTE, data);
		stbi_image_free(data);
	}

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
}

Skybox::~Skybox()
{
	glDeleteTextures(1, &textureId);
}

void Skybox::draw()
{
	if (!shaderProgram->setShaderProgram())
		return;

	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
	shaderProgram->setUniform("skybox", (int)unit);

	shaderProgram->setUniform("modelMatrix", glm::translate(glm::mat4(1.0f), camera->getPosition()));

	model->draw();
}