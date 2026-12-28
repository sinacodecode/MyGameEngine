#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <Renderer/Model.h>
#include <string>
#include <Renderer/shader_s.h>
#include <Renderer/camera.h>
#include <iostream>
#include <stb_image.h>
#include <Scene/SceneObject.h>
#include <Scene/Scene.h>
#include <Renderer/Renderer.h>
#include <array>

//#include "ConfigValues.h"
#include <Core/InputFunctions.h>
#include <Editor/Gui.h>

#include <filesystem>


#include <Renderer/worleyNoise.h>
#include <Renderer/frameBuffer.h>
#include <Renderer/Primitives.h>
#include <Renderer/Geometry.h>
#include <Renderer/CubeMap.h>

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(Rendering::SCR_WIDTH, Rendering::SCR_HEIGHT, "MyGameEngine", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << '\n';
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, InputFunctions::framebuffer_size_callback);

    glfwSetKeyCallback(window, InputFunctions::key_callback);
    glfwSetCursorPosCallback(window, InputFunctions::mouse_callback);
    glfwSetScrollCallback(window, InputFunctions::scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);


    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cout << "Failed to initialize GLAD" << '\n';
        return -1;
    }

    stbi_set_flip_vertically_on_load(0);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_STENCIL_TEST);
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glDepthMask(GL_TRUE);

    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    std::vector<std::unique_ptr<Shader>> shaders;

    shaders.emplace_back(std::make_unique<Shader>("../../Resources/modelLoader.vs", "../../Resources/modelLoader.fs", "default phong"));
    shaders.emplace_back(std::make_unique<Shader>("../../Resources/outLine.vs", "../../Resources/outLine.fs", "outline"));
    shaders.emplace_back(std::make_unique<Shader>("../../Resources/modelLoader.vs", "../../Resources/rgbaAlphaTransparent.fs", "default transparent"));
    shaders.emplace_back(std::make_unique<Shader>("../../Resources/simpleVert.vs", "../../Resources/simpleSharpness.fs" , "sharpness"));
    shaders.emplace_back(std::make_unique<Shader>("../../Resources/skyBox.vs", "../../Resources/skyBox.fs", "skybox"));
    shaders.emplace_back(std::make_unique<Shader>("../../Resources/skyBoxReflection.vs", "../../Resources/skyBoxReflection.fs", "reflective"));

    shaders[3]->use();
    shaders[3]->setInt("screenTexture", 0);
    shaders[4]->use();
    shaders[4]->setInt("skybox", 0);
    shaders[0]->use();
    shaders[0]->setInt("skybox", 0);



    Model ourModel{ std::string("../../Resources/Models/Backpack/Backpack.obj"), 0};
    Model roomModel{ std::string("../../Resources/Models/Room/Room.obj"), 0};

    Light::Color color{ {0.2F, 0.3F, 0.4F}, {0.6F, 0.6F, 0.3F}, {1.0F, 1.0F, 1.0F} };
    Light::PointLight light1{color, glm::vec3(0.4F, 0.5F, 0.4F) };
    Light::PointLight light2{ color, glm::vec3(0.2F, 0.1F, 0.1F) };
    Light::PointLight light3{ color, glm::vec3(0.9F, 0.3F, 0.6F) };
    Light::PointLight light4{ color, glm::vec3(0.3F, 0.7F, 0.4F) };
    
    Light::Attenuation atten{};

    Light::DirectionalLight dirlight{ color, 1.0F, 1.0F, 1.0F };
    Light::SpotLight spotlight{ color, {1.0F, 1.0F, 1.0F}, 1.0F, -1.0F, -1.0F, atten, 1.0F, 2.0F};

    std::vector<std::unique_ptr<Object>> objects{};

    std::vector<std::unique_ptr<Light::LightVariant>> lights;
    lights.emplace_back(std::make_unique<Light::LightVariant>(light1));
    lights.emplace_back(std::make_unique<Light::LightVariant>(light2));
    lights.emplace_back(std::make_unique<Light::LightVariant>(dirlight));
    lights.emplace_back(std::make_unique<Light::LightVariant>(spotlight));

    std::unique_ptr<Scene> mainScene{ std::make_unique<Scene>(Rendering::camera, std::move(objects), std::move(lights), std::move(shaders)) };
    mainScene->m_pointLightCount = 4;

    Gui gui{window};

    Renderer renderer{ std::move(mainScene), shaders };

    auto quad{ Geometry::init(Primitives::quad, {2,2})};
    auto sky{ Geometry::init(Primitives::skyBox,{3}) };

    renderer.getScene()->getShaders()[0]->use();
    renderer.getScene()->getShaders()[5]->setVec3("cameraPos", renderer.getScene()->getSceneCamera().Position);
    renderer.getScene()->getShaders()[5]->setInt("skybox", 0);

    std::vector<std::string> faces
    {
             ("../../Resources/skyBox/1/right.jpg"),
             ("../../Resources/skyBox/1/left.jpg"),
             ("../../Resources/skyBox/1/top.jpg"),
             ("../../Resources/skyBox/1/bottom.jpg"),
             ("../../Resources/skyBox/1/front.jpg"),
             ("../../Resources/skyBox/1/back.jpg")
    };
    std::unique_ptr<GLuint> cubemapTexture = CubeMap::makeCubeMap(faces);



    auto fb1 = std::make_unique<FrameBuffer::FrameBuffer>();

    fb1->init();
    glDisable(GL_STENCIL_TEST);
    while (!glfwWindowShouldClose(window))
    {

        auto currentFrame = static_cast<float>(glfwGetTime());
        Rendering::deltaTime = currentFrame - Rendering::lastFrame;
        Rendering::lastFrame = currentFrame;

        ImGuiIO& io = ImGui::GetIO();
       
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            InputFunctions::ToggleInputMode(window);
        }

        InputFunctions::processInput(window);

        glBindFramebuffer(GL_FRAMEBUFFER, fb1->getID());

        glClearColor(0.5F, 0.5F, 0.5F, 1.0F);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        gui.newWindow();

        gui.renderScene(renderer);

        renderer.render();
        renderer.getScene()->getShaders()[5]->use();
        renderer.getScene()->getShaders()[5]->setVec3("cameraPos", renderer.getScene()->getSceneCamera().Position);


        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glDepthMask(GL_FALSE);

        const glm::mat4 cameraView =
            renderer.getScene()->getSceneCamera().GetViewMatrix();
        const glm::mat4 skyView = glm::mat4(glm::mat3(cameraView));
        renderer.getScene()->getShaders()[4]->use();
        //renderer.setViewMat(glm::mat4(glm::mat3(renderer.getScene()->getSceneCamera().GetViewMatrix()))); // remove translation from the view matrix
        renderer.getScene()->getShaders()[4]->setMat4("view", skyView);
        renderer.getScene()->getShaders()[4]->setMat4("projection", renderer.getProjectionMat());

        // skybox cube
        glBindVertexArray(*sky);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, *cubemapTexture);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);



        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDisable(GL_STENCIL_TEST);
        glDisable(GL_DEPTH_TEST);

        renderer.getScene()->getShaders()[3]->use();
        glBindVertexArray(*quad);
        glBindTexture(GL_TEXTURE_2D, fb1->getTexAttachment());
        glDrawArrays(GL_TRIANGLES, 0, 6);

        gui.renderWindow();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
