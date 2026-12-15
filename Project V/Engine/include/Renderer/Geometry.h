#ifndef GEOMETRY_H
#define GEOMETRY_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <vector>

namespace Geometry
{
	std::unique_ptr<GLuint> init(std::vector<float> meshVertices)
	{

		GLuint quadVAO, quadVBO;
		glGenVertexArrays(1, &quadVAO);
		glGenBuffers(1, &quadVBO);
		glBindVertexArray(quadVAO);
		glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
		glBufferData(GL_ARRAY_BUFFER, meshVertices.size() * sizeof(float), meshVertices.data(), GL_STATIC_DRAW);
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
		return std::make_unique<GLuint>(quadVAO);
	}
};

#endif