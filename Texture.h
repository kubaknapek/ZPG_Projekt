#pragma once
#include <glad/gl.h>
#include <string>

class Texture
{
public:
	Texture(const std::string& path, GLuint unit = 0);
	~Texture();

	void bind() const;
	GLuint getUnit() const { return unit; }

private:
	GLuint id;
	GLuint unit;
};