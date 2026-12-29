#ifndef GEOMETRY_H
#define GEOMETRY_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <vector>

namespace Geometry
{
	extern std::unique_ptr<GLuint> init(const std::vector<float>& meshVertices, std::initializer_list<int> attribLayout);
};

#endif