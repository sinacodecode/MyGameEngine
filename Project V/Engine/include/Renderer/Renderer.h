#ifndef RENDERER_H
#define RENDERER_H

#include <Scene/Scene.h>
#include <Renderer/shader_s.h>

class Renderer
{
public:

	Renderer(Renderer&) = delete;
	Renderer& operator = (Renderer&) = delete;

	Renderer(Renderer&&) = default;
	Renderer& operator = (Renderer&&) = default;

	Renderer(std::unique_ptr<Scene> scene, std::vector<std::unique_ptr<Shader>>& shaders)
		:m_scene { std::move(scene) }, m_shaders{ shaders }
	{
		
	}

	glm::mat4 getViewMat() const
	{
		return m_view;
	}
	glm::mat4 getProjectionMat() const
	{
		return m_projection;
	}

	void setViewMat(glm::mat4 view)
	{
		m_view = view;
	}


	void setProjectionMat(glm::mat4 proj)
	{
		m_projection = proj;
	}


	const std::unique_ptr<Scene>& getScene() const { return m_scene; };
	void render();
private:
	void updateScene();
	void clearBuffers();
	void renderOpaqueObjects();
	void renderTransparentObjects();
	void renderOutlinedObject();
	std::unique_ptr<Scene> m_scene;
	std::vector<std::unique_ptr<Shader>>& m_shaders;

	glm::mat4 m_projection{ glm::mat4(1.0F) };
	glm::mat4 m_view{ glm::mat4(1.0F) };
};

#endif