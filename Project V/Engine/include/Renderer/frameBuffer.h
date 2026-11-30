#pragma once
class FrameBuffer
{
public:
	FrameBuffer()
	{
		setFrameBuffer();
		makeFrameBuffer();
	}
	FrameBuffer(GLsizei size, GLuint id)
		:m_size{size}, m_id{id}
	{
		makeFrameBuffer();
	}
	~FrameBuffer();
private:
	void makeFrameBuffer();
	void setFrameBuffer();
	void addTextureAttachment() const;
	void addRenderBufferAttachment() const;

	GLsizei m_size{};
	GLuint m_id{};
};