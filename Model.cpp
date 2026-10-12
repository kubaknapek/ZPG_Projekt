#include "Model.h"

Model::Model(const float* data, GLsizeiptr sizeInBytes, bool withColors)
	: vbo(0), vao(0), count(0)
{
	const GLsizei floatsPerVertex = withColors ? 9 : 6;
	const GLsizei stride = floatsPerVertex * sizeof(float);

	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeInBytes, data, GL_STATIC_DRAW);

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid*)0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid*)(3 * sizeof(float)));

	if (withColors)
	{
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid*)(6 * sizeof(float)));
	}

	count = (GLsizei)(sizeInBytes / stride);
}

Model::~Model()
{
	glDeleteVertexArrays(1, &vao);
	glDeleteBuffers(1, &vbo);
}

void Model::draw()
{
	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLES, 0, count);
}