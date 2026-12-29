#include <variant>
#include <charconv>

#include <Editor/Gui.h>
#include <GLFW/glfw3.h>

#include <Scene/SceneObject.h>
#include <Core/InputFunctions.h>
#include <Scene/Scene.h>

void attenuationGUI(Light::Attenuation& atten)
{
    ImGui::DragFloat("constant:", &atten.constant);
    ImGui::DragFloat("linear:", &atten.linear);
    ImGui::DragFloat("quadratic:", &atten.quadratic);
}

void Gui::renderScene(const Renderer& renderer)
{
    ImGui::SetNextWindowPos(ImVec2(0.0F, 0.0F), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(400.0F, 600.0F), ImGuiCond_FirstUseEver);

    ImGuiIO& m_io = ImGui::GetIO();
    m_io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    const auto& lights = renderer.getScene()->getSceneLights();

    if (ImGui::TreeNode("Scene"))
    {
        objectsMenu(renderer);
        lightsMenu(renderer);
    }

    ImGui::Text("mouse Pos: (%g, %g)", ImGui::GetMousePos().x, ImGui::GetMousePos().y);
}

void Gui::newWindow()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::ShowDemoWindow();
}

void Gui::renderWindow()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Gui::objectsMenu(const Renderer& renderer)
{

    static int item_selected_idx = -1;
    static bool item_highlight = false;
    static const char* modelTypes[32]{"Object"};
    int item_highlighted_idx = -1;

    static char stringBuffer[32 * 16];
    char* currentBufferPos = stringBuffer;
    std::size_t i = 0;
    for (const auto& Object : renderer.getScene()->getSceneObjects())
    {
        auto x = Object->m_ID;
        if (i >= 32) break;

        auto [ptr, ec] = std::to_chars(currentBufferPos, currentBufferPos + 15, Object->m_ID);

        if (ec == std::errc{}) {
            *ptr = '\0';
            modelTypes[i] = currentBufferPos;
            currentBufferPos = ptr + 1;
        }

        i++;
    }

    if (ImGui::CollapsingHeader("Model", ImGuiTreeNodeFlags_None))
    {
        //ImGui::Checkbox("backpack", )
        ImGui::Text("TBA");
        ImGui::Text("Window Pos: (%g, %g)", ImGui::GetWindowPos().x, ImGui::GetWindowPos().y);

        auto& objects = renderer.getScene()->getSceneObjects();
        if (ImGui::BeginListBox("##listbox 2", ImVec2(-FLT_MIN, 5 * ImGui::GetTextLineHeightWithSpacing())))
        {
            for (int n = 0; n < objects.size(); n++)
            {
                ImGui::PushID(objects[n]->m_ID);
                bool is_selected = (item_selected_idx == n);
                ImGuiSelectableFlags flags = (item_highlighted_idx == n) ? ImGuiSelectableFlags_Highlight : 0;
                if (ImGui::Selectable(objects[n]->m_name.c_str(), is_selected, flags))
                {
                    if (is_selected)
                    {
                        ImGui::SetItemDefaultFocus();

                        item_selected_idx = -1;
                        Rendering::selectedObject = -1;
                    }
                    else
                    {
                        item_selected_idx = n;
                        Rendering::selectedObject = n;
                    }
                }
                if (is_selected)
                    ImGui::SetItemDefaultFocus();

                ImGui::Separator();
                ImGui::PopID();
            }
            ImGui::EndListBox();
        }

        std::vector<const char*> shaderNamePreview{};
        for (const auto& n : renderer.getScene()->getShaders())
        {
            shaderNamePreview.emplace_back(n->m_name.c_str());
        }

        for (size_t j = 0; j < objects.size(); j++)
        {

            ImGui::PushID(static_cast<int>(objects[j]->m_ID));

            ImGui::Text(std::string(std::string("Model name: ") + objects[j]->m_name + '[' + std::to_string(objects[j]->m_ID) + ']').c_str());
            if (!shaderNamePreview.empty())
            {

                int selectedShaderIndex = renderer.getScene()->getSceneObjects()[j]->getObjectModel().getShader();

                if (ImGui::BeginCombo("Shader", shaderNamePreview[selectedShaderIndex]))
                {
                    for (int n = 0; n < shaderNamePreview.size(); n++)
                    {
                        const bool is_selected = (selectedShaderIndex == n);
                        if (ImGui::Selectable(shaderNamePreview[n], is_selected))
                        {
                            
                            renderer.getScene()->getSceneObjects()[j]->getObjectModel().setShader(n);
                            selectedShaderIndex = n;
                        }

                        if (is_selected)
                            ImGui::SetItemDefaultFocus();
                    }
                    ImGui::EndCombo();
                }
            }
            ImGui::DragFloat3("Position:##05", &objects[j]->m_pos.x);
            //ImGui::DragFloat3("rotation Axis:##03", &objects[j]->m_rotationAxis.x, 0.01F, 0.0F, 1.0F);
            //ImGui::DragFloat("Rotation##03", &objects[j]->m_rotation, 1.0F, -360.0F, 360.0F);
            ImGui::DragFloat("X Rotation##05", &objects[j]->m_rotationX, 1.0F, -360.0F, 360.0F);
            ImGui::DragFloat("Y Rotation##05", &objects[j]->m_rotationY, 1.0F, -360.0F, 360.0F);
            ImGui::DragFloat("Z Rotation##05", &objects[j]->m_rotationZ, 1.0F, -360.0F, 360.0F);

            ImGui::SameLine();

            bool remove = ImGui::Button("Remove");

            ImGui::Separator();

            if (remove)
            {
                renderer.getScene()->removeObjectAt(j);
                if (renderer.getScene()->getSceneObjects().empty())
                {                    
                    ImGui::PopID();
                    break;
                }
                break;
            }

            ImGui::PopID();

        }

        if (ImGui::Button("AddRoom"))
        {
            renderer.getScene()->pushObject(std::make_unique<Object>(std::make_unique<Model>("../../Resources/Models/Room/Room.obj", 0), renderer.getScene()->m_nextID++, "room"));
        }

        if (ImGui::Button("AddBackpack"))
        {
            renderer.getScene()->pushObject(std::make_unique<Object>(std::make_unique<Model>("../../Resources/Models/Backpack/Backpack.obj", 5), renderer.getScene()->m_nextID++, "Backpack"));
        }

        if (ImGui::Button("AddGrass"))
        {
            renderer.getScene()->pushObject(std::make_unique<Object>(std::make_unique<Model>("../../Resources/Models/Grass/Grass.obj", 0), renderer.getScene()->m_nextID++, "Grass"));
        }

        if (ImGui::Button("AddGlassBottle"))
        {
            renderer.getScene()->pushObject(std::make_unique<Object>(std::make_unique<Model>("../../Resources/Models/GlassBottle/GlassBottle.obj", 2), renderer.getScene()->m_nextID++, "GlassBottle", true));
        }

    }
}

void Gui::lightsMenu(const Renderer& renderer)
{

    static int selectedLight = 0;
    static const char* lightTypes[] = { "Point Light", "Directional Light", "Spot Light" };

    if (ImGui::CollapsingHeader("Light", ImGuiTreeNodeFlags_None))
    {
        auto& lights = renderer.getScene()->getSceneLights();
        for (size_t i = 0; i < lights.size(); i++)
        {
            ImGui::PushID(static_cast<int>(i));
            std::visit(overloaded
                {
                [i](Light::PointLight& pl) // Explicitly name 'pl' to avoid scope shadow
                    {
                        ImGui::Text("Point Light #%d", static_cast<int>(i + 1));
                        ImGui::DragFloat3("Position:", &pl.position.x);

                        ImGui::ColorEdit3("Ambient Light Color", &pl.color.ambient.x);
                        ImGui::ColorEdit3("diffuse Light Color", &pl.color.diffuse.x);
                        ImGui::ColorEdit3("specular Light Color", &pl.color.specular.x);
                        attenuationGUI(pl.attenuation);
                    },
                [i](Light::DirectionalLight& dl)
                    {
                        ImGui::Text("Directional Light #%d", static_cast<int>(i + 1));

                        ImGui::DragFloat("X Rotation##03", &dl.rotationX, 1.0F, -360.0F, 360.0F);
                        ImGui::DragFloat("Y Rotation##03", &dl.rotationY, 1.0F, -360.0F, 360.0F);
                        ImGui::DragFloat("Z Rotation##03", &dl.rotationZ, 1.0F, -360.0F, 360.0F);

                        ImGui::ColorEdit3("Ambient Light Color", &dl.color.ambient.x);
                        ImGui::ColorEdit3("diffuse Light Color", &dl.color.diffuse.x);
                        ImGui::ColorEdit3("specular Light Color", &dl.color.specular.x);
                    },
                [i](Light::SpotLight& sl)
                    {
                        ImGui::Text("Spot Light #%d", static_cast<int>(i + 1));
                        ImGui::DragFloat3("Position:", &sl.position.x);
                        //ImGui::DragFloat3("Direction:", &sl.direction.x);

                        ImGui::DragFloat("X Rotation##03", &sl.rotationX, 1.0F, -360.0F, 360.0F);
                        ImGui::DragFloat("Y Rotation##03", &sl.rotationY, 1.0F, -360.0F, 360.0F);
                        ImGui::DragFloat("Z Rotation##03", &sl.rotationZ, 1.0F, -360.0F, 360.0F);

                        ImGui::ColorEdit3("Ambient Light Color:", &sl.color.ambient.x);
                        ImGui::ColorEdit3("diffuse Light Color:", &sl.color.diffuse.x);
                        ImGui::ColorEdit3("specular Light Color:", &sl.color.specular.x);

                        ImGui::DragFloat("Cut off:", &sl.cutOff);
                        ImGui::DragFloat("outer cut off:", &sl.outerCutOff);

                        attenuationGUI(sl.attenuation);
                    },
                }, *lights[i]);

            ImGui::SameLine();

            bool remove = ImGui::Button("Remove");

            ImGui::Separator();

            if (remove)
            {
                renderer.getScene()->removeLightAt(i);
            }
            ImGui::PopID();
        }
        if (ImGui::Combo("Add Lights", &selectedLight, lightTypes, IM_ARRAYSIZE(lightTypes)))
        {

            printf("Selected item changed to: %s\n", lightTypes[selectedLight]);
            switch (selectedLight)
            {
            case 0:
                renderer.getScene()->pushLight(std::make_unique<Light::LightVariant>(Light::PointLight{}));
                break;
            case 1:
                renderer.getScene()->pushLight(std::make_unique<Light::LightVariant>(Light::DirectionalLight{}));
                break;
            case 2:
                renderer.getScene()->pushLight(std::make_unique<Light::LightVariant>(Light::SpotLight{}));
                break;
            }
        }
    }
    ImGui::TreePop();
}