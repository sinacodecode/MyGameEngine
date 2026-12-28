#ifndef SCENE_H
#define SCENE_H

#include <Scene/SceneObject.h>
#include <Renderer/Light.h>

#include <vector>

class Scene
{
public:
	Scene(Camera& camera, std::vector<std::unique_ptr<Object>> objects, std::vector< std::unique_ptr<Light::LightVariant>> lights, std::vector<std::unique_ptr<Shader>> shaders)
		:m_camera{ camera }, m_objects{ std::move(objects) }, m_lights{ std::move(lights) }, m_shaders{ std::move(shaders) }
	{
	}
	Scene(Scene&) = delete;
	Scene& operator = (Scene&) = delete;

	void pushObject(std::unique_ptr<Object> object)
	{
		m_objects.emplace_back(std::move(object));
	}
	void popObject()
	{
		if(!m_objects.empty())
			m_objects.pop_back();
	}

	void pushLight(std::unique_ptr<Light::LightVariant> light)
	{
		if (light->index() == 0)
		{
			m_pointLightCount++;
		}
		m_lights.emplace_back(std::move(light));
	}
	void popLights()
	{
		if (!m_lights.empty())
			m_lights.pop_back();
	}

	void pushShader(std::unique_ptr<Shader> shader)
	{
		m_shaders.emplace_back(std::move(shader));
	}

	void popShader()
	{
		if (!m_shaders.empty())
			m_shaders.pop_back();
	}

	void removeShaderAt(size_t index)
	{
		if (index < m_shaders.size())
			m_shaders.erase(m_shaders.begin() + static_cast<std::vector<std::unique_ptr<Shader>>::difference_type>(index));
	}

	void removeObjectAt(size_t index)
	{
		if (index < m_objects.size())
			m_objects.erase(m_objects.begin() + static_cast<std::vector<std::unique_ptr<Object>>::difference_type>(index));
	}

	void removeLightAt(size_t index)
	{
		if(index < m_lights.size())
		if (m_lights.at(index)->index() == 0)
		{
			m_pointLightCount--;
		}
		m_lights.erase(m_lights.begin() + static_cast<std::vector<std::unique_ptr<Light::LightVariant>>::difference_type>(index));
	}

	const std::vector<std::unique_ptr<Shader>>& getShaders() const
	{
		return m_shaders;
	}

	int m_nextID{};
	int m_pointLightCount{};
	std::vector< std::unique_ptr<Object>>& getSceneObjects() { return m_objects; }
	const std::vector< std::unique_ptr<Light::LightVariant>>& getSceneLights() const { return m_lights; }
	Camera& getSceneCamera() { return m_camera; }
private:
	std::vector<std::unique_ptr<Object>> m_objects{};
	std::vector<std::unique_ptr<Light::LightVariant>> m_lights{};
	std::vector<std::unique_ptr<Shader>> m_shaders{};
	Camera& m_camera;

};

#endif