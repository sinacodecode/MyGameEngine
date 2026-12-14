#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <Core/ConfigValues.h>
#include <Renderer/renderBuffer.h>

namespace FrameBuffer
{
	class FrameBuffer
	{
	public:
		FrameBuffer()
		{
			glGenFramebuffers(1, &m_id);
			glBindFramebuffer(GL_FRAMEBUFFER, m_id);
			glBindFramebuffer(GL_FRAMEBUFFER, 0);
		}
		
		FrameBuffer(FrameBuffer&) = delete;
		FrameBuffer operator=(FrameBuffer&) = delete;

		FrameBuffer(FrameBuffer&& frameBuffer) noexcept
			:m_id{ frameBuffer.m_id }
		{
			frameBuffer.m_id = 0;
		}

		~FrameBuffer()
		{
			if (m_id != 0)
			{
				glDeleteFramebuffers(1, &m_id);
			}
		}

		GLuint getID() const
		{
			return m_id;
		}
		GLuint getSize() const
		{
			return m_size;
		}
		GLuint getTexAttachment() const
		{
			return m_textureAttachment;
		}
		
		void init();
		void attachTexture();
		void attachRenderBuffer() ;


	private:
		std::unique_ptr<RenderBuffer> m_rbo;
		GLuint m_id{};
		GLsizei m_size{};
		GLuint m_textureAttachment{};
		void makeFrameBuffer();
		
	};

	GLuint createTexture();

	void setPlane();
}

#endif