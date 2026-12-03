#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H
#include <Core/ConfigValues.h>

namespace FrameBuffer
{
	class FrameBuffer
	{
	public:
		FrameBuffer()
		{
			setFrameBuffer();
			makeFrameBuffer();
		}
		FrameBuffer(GLsizei size, GLuint id)
			:m_size{ size }, m_id{ id }
		{
			makeFrameBuffer();
		}
		~FrameBuffer();
		void attachTexture() const;
		void attachRenderBuffer() const;

	private:
		void makeFrameBuffer();
		void setFrameBuffer();

		GLsizei m_size{};
		GLuint m_id{};
	};

	GLuint createTexture();

	GLuint createRenderBufferObject();

	void setPlane();
}

#endif