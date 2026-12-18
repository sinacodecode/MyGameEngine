#ifndef GEOMETRY_H
#define GEOMETRY_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <vector>

namespace Geometry
{
	std::unique_ptr<GLuint> init(const std::vector<float>& meshVertices, std::initializer_list<int> attribLayout)
	{

		GLuint quadVAO, quadVBO;
		glGenVertexArrays(1, &quadVAO);
		glGenBuffers(1, &quadVBO);
		glBindVertexArray(quadVAO);
		glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
		glBufferData(GL_ARRAY_BUFFER, meshVertices.size() * sizeof(float), meshVertices.data(), GL_STATIC_DRAW);
		//glEnableVertexAttribArray(0);
		//glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

		int strideFloats = 0;
		for (int a : attribLayout) strideFloats += a;
		const GLsizei stride = strideFloats * static_cast<GLsizei>(sizeof(float));

		size_t offset = 0;
		GLuint location{ 0 };
		for (auto& component : attribLayout)
		{
			glEnableVertexAttribArray(location);
			glVertexAttribPointer(location, component, GL_FLOAT, GL_FALSE, stride , reinterpret_cast<void*>(offset * sizeof(float)));
			offset += static_cast<size_t>(component);
			++location;
		}
		glBindVertexArray(0);
		return std::make_unique<GLuint>(quadVAO);
	}
};

#endif