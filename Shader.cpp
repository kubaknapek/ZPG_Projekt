#include "Shader.h"

#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <stdlib.h>

Shader::Shader(GLenum type, const char* file)
{
	id = glCreateShader(type);

	std::ifstream in(file);
	if (!in.is_open())
	{
		std::cout << "Unable to open file " << file << std::endl;
		exit(-1);
	}
	std::string code((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

	const char* source = code.c_str();
	glShaderSource(id, 1, &source, nullptr);
	glCompileShader(id);

	GLint success;
	glGetShaderiv(id, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		char infoLog[1024];
		glGetShaderInfoLog(id, sizeof(infoLog), nullptr, infoLog);
		std::cout << "Shader failed (" << file << "):\n" << infoLog << std::endl;
		glDeleteShader(id);
		std::cin.get();
		exit(1);
	}
}

Shader::~Shader()
{
	glDeleteShader(id);
}