#ifndef CUBEMAP_H
#define CUBEMAP_H
#include <memory>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <stb_image.h>

namespace CubeMap
{
	std::unique_ptr<GLuint> makeCubeMap(std::vector<std::string> textures_faces)
	{
		GLuint textureID;
		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);


		int width, height, nrChannels;
		unsigned char* data;
		int index=0;
		for (std::string i: textures_faces)
		{
			if (i.empty())
			{
				std::cout << "ERROR: makeCubeMap(std::vector<std::string> textures_faces) is empty\n";
			}
			data = stbi_load(i.c_str(), &width, &height, &nrChannels, 0);
			if (width != height)
				std::cerr << "face " << i << " is " << width << "x" << height
				<< " — cubemap faces must be square\n";
			glTexImage2D(
				GL_TEXTURE_CUBE_MAP_POSITIVE_X + index,
				0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data
			);
		
			index++;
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