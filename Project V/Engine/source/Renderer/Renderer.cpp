#include <Renderer/Renderer.h>
#include <Renderer/Transformations.h>
#include <variant>
#include <map>

#include <Renderer/Geometry.h>
#include <Renderer/Primitives.h>

//NEEDS REFACTORING !!!

void Renderer::render()
{
    m_projection = glm::perspective(glm::radians(m_scene->getSceneCamera().Zoom), (float)Rendering::SCR_WIDTH / (float)Rendering::SCR_HEIGHT, 0.1f, 100.0f);
    m_view = m_scene->getSceneCamera().GetViewMatrix();

    clearBuffers();

    glDisable(GL_STENCIL_TEST);

    updateScene();
    renderOpaqueObjects();
    renderSkyBox();
    renderOutlinedObject();
    renderTransparentObjects();

    glStencilMask(0xFF);
    glDisable(GL_STENCIL_TEST);
    glEnable(GL_DEPTH_TEST);
}

void Renderer::updateScene()
{

    for (auto& lights : m_scene->getSceneLights())
    {
        
        std::visit(overloaded
            {
                [&](Light::PointLight& light)
                {
                    glm::mat4 lightMatrix = glm::mat4(1.0f);
                    Transformations::translate(lightMatrix, light.position);
                },
                [&](Light::DirectionalLight& light)
                {
                    glm::mat4 lightMatrix = glm::mat4(1.0f);
                    Transformations::rotateEuler(lightMatrix, light.rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
                    Transformations::rotateEuler(lightMatrix, light.rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
                    Transformations::rotateEuler(lightMatrix, light.rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));
                },
                [&](Light::SpotLight& light)
                {
                    glm::mat4 lightMatrix = glm::mat4(1.0f);
                    Transformations::translate(lightMatrix, light.position);
                    Transformations::rotateEuler(lightMatrix, light.rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
                    Transformations::rotateEuler(lightMatrix, light.rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
                    Transformations::rotateEuler(lightMatrix, light.rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));
                }
            }, *lights);
    }
}

void Renderer::renderOpaqueObjects()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_STENCIL_TEST);

    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilMask(0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    for (auto& object : m_scene->getSceneObjects())
    {
        if (object->m_isTransparent)
            continue;
        //Shader& shader = *m_shaders[object->getObjectModel().m_shaderID];
        Shader& shader = *m_scene->getShaders()[object->getObjectModel().m_shaderID];
        shader.use();
        
        glm::mat4 model = glm::mat4(1.0f);
        Transformations::translate(model, object->m_pos);
        //Transformations::rotateEuler(model, object->m_rotation, object->m_rotationAxis);
        Transformations::rotateEuler(model, object->m_rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        Transformations::rotateEuler(model, object->m_rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
        Transformations::rotateEuler(model, object->m_rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));


        Transformations::scale(model, glm::vec3(1.0f));

        bool selected = (Rendering::selectedObject >= 0 && Rendering::selectedObject < m_scene->getSceneObjects().size() && object == m_scene->getSceneObjects()[Rendering::selectedObject]);

        shader.setMat4("projection", m_projection);
        shader.setMat4("view", m_view);
        shader.setMat4("model", model);

        int pointLightIndex{ 0 };
        for (auto& l : m_scene->getSceneLights())
        {
            std::visit(overloaded
                {
                    [&](Light::PointLight light)
                    {

                        shader.setLight("pointLights[" + std::to_string(pointLightIndex) + "]", light);
                        ++pointLightIndex;
                    },
                    [&](Light::DirectionalLight light)
                    {
                        shader.setLight("dirLight", light);
                    },
                    [&](Light::SpotLight light)
                    {
                        shader.setLight("spotLight", light);
                    }
                }, *l);
        }

        shader.setInt("numberOfPointLights", pointLightIndex);
        shader.setVec3("viewPos", m_scene->getSceneCamera().Position);

        object->getObjectModel().Draw(shader);
    }
}

void Renderer::renderOutlinedObject()
{
    glEnable(GL_STENCIL_TEST);

    if (Rendering::selectedObject < 0 ||
        Rendering::selectedObject >= m_scene->getSceneObjects().size())
    {
        return;
    }
    
    auto& selectedTransparent = m_scene->getSceneObjects()[Rendering::selectedObject];

    glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
    glStencilMask(0x00);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    
    //m_shaders[1]->use();
    m_scene->getShaders()[1]->use();

    glm::mat4 outlineModel(1.0f);
    Transformations::translate(outlineModel, m_scene->getSceneObjects()[Rendering::selectedObject]->m_pos);
    Transformations::rotateEuler(outlineModel, m_scene->getSceneObjects()[Rendering::selectedObject]->m_rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
    Transformations::rotateEuler(outlineModel, m_scene->getSceneObjects()[Rendering::selectedObject]->m_rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
    Transformations::rotateEuler(outlineModel, m_scene->getSceneObjects()[Rendering::selectedObject]->m_rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));
    Transformations::scale(outlineModel, glm::vec3(Shaders::outlineScale));

    m_scene->getShaders()[1]->setMat4("projection", m_projection);
    m_scene->getShaders()[1]->setMat4("view", m_view);
    m_scene->getShaders()[1]->setMat4("model", outlineModel);

    m_scene->getSceneObjects()[Rendering::selectedObject]->getObjectModel().Draw(*m_scene->getShaders()[1]);

    glStencilMask(0xFF);
    glStencilFunc(GL_ALWAYS, 0, 0xFF);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
}

void Renderer::renderTransparentObjects()
{
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);

    std::vector<Object*> transparentObjects{};
    for (auto& object : m_scene->getSceneObjects())
    {
        std::cout << object->m_isTransparent<<'\n';
        if (object->m_isTransparent)
        {
            transparentObjects.push_back(object.get());
        }
    }
    if (2 <= transparentObjects.size())
    {
        std::sort(transparentObjects.begin(), transparentObjects.end(),
            [&](const Object* a, const Object* b)
            {
                std::cout << "sorting transparent objects!\n";
                float distanceA = glm::length(m_scene->getSceneCamera().Position - a->m_pos);
                float distanceB = glm::length(m_scene->getSceneCamera().Position - b->m_pos);
                return distanceA > distanceB;
            }
        );
    }
    for (auto& object : transparentObjects)
    {
        Shader& shader = *m_scene->getShaders()[object->getObjectModel().m_shaderID];
        shader.use();

        glm::mat4 model = glm::mat4(1.0f);
        Transformations::translate(model, object->m_pos);
        Transformations::rotateEuler(model, object->m_rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        Transformations::rotateEuler(model, object->m_rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
        Transformations::rotateEuler(model, object->m_rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));
        Transformations::scale(model, glm::vec3(1.0f));

        bool selected = (Rendering::selectedObject >= 0 && Rendering::selectedObject < transparentObjects.size() && object == m_scene->getSceneObjects()[Rendering::selectedObject].get());

        shader.setMat4("projection", m_projection);
        shader.setMat4("view", m_view);
        shader.setMat4("model", model);

        int pointLightIndex{ 0 };
        for (auto& l : m_scene->getSceneLights())
        {
            std::visit(overloaded
                {
                    [&](Light::PointLight light)
                    {

                        shader.setLight("pointLights[" + std::to_string(pointLightIndex) + "]", light);
                        ++pointLightIndex;
                    },
                    [&](Light::DirectionalLight light)
                    {
                        shader.setLight("dirLight", light);
                    },
                    [&](Light::SpotLight light)
                    {
                        shader.setLight("spotLight", light);
                    }
                }, *l);
        }

        shader.setInt("numberOfPointLights", pointLightIndex);
        shader.setVec3("viewPos", m_scene->getSceneCamera().Position);
        object->getObjectModel().Draw(shader);
    }
}

void Renderer::renderSkyBox()
{

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);
    glDisable(GL_STENCIL_TEST);
    const glm::mat4 cameraView =
        getScene()->getSceneCamera().GetViewMatrix();
    const glm::mat4 skyView = glm::mat4(glm::mat3(cameraView));
    getScene()->getShaders()[4]->use();
    getScene()->getShaders()[4]->setMat4("view", skyView);
    getScene()->getShaders()[4]->setMat4("projection", m_projection);

    auto sky{ Geometry::init(Primitives::skyBox,{3}) };

    glBindVertexArray(*sky);
    glActiveTexture(GL_TEXTURE0);
    if (m_scene->getCubeMaps().empty())
        return;
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_scene->getCubeMaps()[0]);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
    glDisable(GL_DEPTH_TEST);
}

void Renderer::clearBuffers()
{
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilMask(0xFF);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

