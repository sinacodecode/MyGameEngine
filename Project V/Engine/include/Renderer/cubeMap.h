#ifndef CUBEMAP_H
#define CUBEMAP_H
#include <memory>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <stb_image.h>

class CubeMap
{
	std::unique_ptr<GLuint> makeCubeMap(std::vector<std::string> textures_faces)
	{
		GLuint textureID;
		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);


		int width, height, nrChannels;
		unsigned char* data;
		for (unsigned int i = 0; i < textures_faces.size(); i++)
		{
			data = stbi_load(textures_faces[i].c_str(), &width, &height, &nrChannels, 0);
			glTexImage2D(
				GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
				0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data
			);
		}

		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

		return std::make_unique<GLuint>(textureID);
	}

};

#endif