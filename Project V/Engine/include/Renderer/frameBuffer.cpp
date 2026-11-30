#ifndef FRAMEBUFFERS_H
#define FRAMEBUFFERS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "frameBuffer.h"

#include <iostream>

void FrameBuffer::makeFrameBuffer()
{
	glGenFramebuffers(m_size, &m_id);
	glBindFramebuffer(GL_FRAMEBUFFER, m_id);

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		std::cout << "FrameBuffer Error:: FRAME BUFFER IS NOT COMPLETE\n";
	}
}

void FrameBuffer::setFrameBuffer()
{
	m_size = 1;
}

void FrameBuffer::addTextureAttachment() const
{
}

void FrameBuffer::addRenderBufferAttachment() const
{
}

FrameBuffer::~FrameBuffer()
{
	glDeleteFramebuffers(m_size, &m_id);
}

#endif