#ifndef RENDERBUFFER_H
#define RENDERBUFFER_H
#include <Core/ConfigValues.h>

class RenderBuffer
{
public:
	RenderBuffer(int width, int height, GLint internalFormat = GL_DEPTH24_STENCIL8)
	{
		glGenRenderbuffers(1, &m_id);
		glBindRenderbuffer(GL_RENDERBUFFER, m_id);

		glRenderbufferStorage(GL_RENDERBUFFER, internalFormat, width, height);
		
		glBindRenderbuffer(GL_RENDERBUFFER, 0);
	}
	~RenderBuffer()
	{
		if (m_id != 0)
		{
			glDeleteRenderbuffers(1, &m_id);
		}
	}
	RenderBuffer(const RenderBuffer&) = delete;
	RenderBuffer operator=(const RenderBuffer&) = delete;

	RenderBuffer(RenderBuffer&& renderBuff) noexcept
		: m_id{ renderBuff.m_id }
	{
		renderBuff.m_id = 0;
	}

	void bind() const
	{
		glBindRenderbuffer(GL_RENDERBUFFER, m_id);
	}

	void unbind() const
	{
		glBindRenderbuffer(GL_RENDERBUFFER, 0);
	}

	GLuint getID() const
	{
		return m_id;
	}
private:
	GLuint m_id{0};
};

#endif