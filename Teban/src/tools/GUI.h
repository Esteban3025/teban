#ifndef GUI_h
#define GUI_h

#include <Teban/src/tools/Global.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

#include <iostream>
#include <string>

void lightsInfoWindow()
{
    ImGui::Begin("Editor", &my_tool_active, ImGuiWindowFlags_MenuBar);

    if (ImGui::TreeNode("Model"))
    {
        ImGui::Spacing();
        ImGui::DragFloat3("Model Scale", &modelScale.x);
        ImGui::DragFloat3("Model Position", &modelPos.x);
        ImGui::DragFloat("Model Shininess", &modelShininess);

        ImGui::TextColored(ImVec4(1, 1, 0, 1), "Model Stuff");
        ImGui::BeginChild("Scrolling");
        ImGui::Text("Model Position: (%.2f, %.2f, %.2f)", modelPos.x, modelPos.y, modelPos.z);
        ImGui::Text("Model Shininess: (%.2f)", modelShininess);
        ImGui::Text("Model Scale: (%.2f, %.2f, %.2f)", modelScale.x, modelScale.y, modelScale.z);
       
        ImGui::EndChild();

        ImGui::TreePop();
        ImGui::Spacing();
    }
    
    if (ImGui::TreeNode("Directional light"))
    {
        ImGui::Spacing();
        ImGui::DragFloat3("Light Direction", &directionalLightDirection.x);
        ImGui::ColorEdit3("Ambient", &dirLightAmbient.x);
        ImGui::ColorEdit3("Diffuse", &dirLightDiffuse.x);
        ImGui::ColorEdit3("Specular", &dirLightSpecular.x);

        ImGui::TextColored(ImVec4(1, 1, 0, 1), "Directional light Stuff");
        ImGui::BeginChild("Scrolling");
        ImGui::Text("Directional Light Direction: (%.2f, %.2f, %.2f)", directionalLightDirection.x, directionalLightDirection.y, directionalLightDirection.z);
        ImGui::Text("Ambient: (%.2f, %.2f, %.2f)", dirLightAmbient.x, dirLightAmbient.y, dirLightAmbient.z);
        ImGui::Text("Diffuse: (%.2f, %.2f, %.2f)", dirLightDiffuse.x, dirLightDiffuse.y, dirLightDiffuse.z);
        ImGui::Text("Specular: (%.2f, %.2f, %.2f)", dirLightSpecular.x, dirLightSpecular.y, dirLightSpecular.z);
        ImGui::EndChild();

        ImGui::TreePop();
        ImGui::Spacing();
    }

    for (int i = 0; i <= 3; ++i)
    {
        std::string resultado = "Points lights " + std::to_string(i + 1);
        ImGui::PushID(i);
        if (ImGui::TreeNode(resultado.c_str()))
        {

            ImGui::Text("Point Light %d", i);
            ImGui::Spacing();
            ImGui::DragFloat3("Points light position", &pointLightPositions[i].x);
            ImGui::ColorEdit3("Ambient", &pointLightAmbients[i].x);
            ImGui::ColorEdit3("Diffuse", &pointLightDiffuse[i].x);
            ImGui::ColorEdit3("Specular", &pointLightSpecular[i].x);

            ImGui::TextColored(ImVec4(1, 1, 0, 1), "Points lights Stuff");
            ImGui::BeginChild("Scrolling");
            ImGui::Text("Point light position: (%.2f, %.2f, %.2f)", pointLightPositions[i].x, pointLightPositions[i].y, pointLightPositions[i].z);
            ImGui::Text("Ambient: (%.2f, %.2f, %.2f)", pointLightAmbients[i].x, pointLightAmbients[i].y, pointLightAmbients[i].z);
            ImGui::Text("Diffuse: (%.2f, %.2f, %.2f)", pointLightDiffuse[i].x, pointLightDiffuse[i].y, pointLightDiffuse[i].z);
            ImGui::Text("Specular: (%.2f, %.2f, %.2f)", pointLightSpecular[i].x, pointLightSpecular[i].y, pointLightSpecular[i].z);
            ImGui::EndChild();

            ImGui::TreePop();
            ImGui::Spacing();
        }
        ImGui::PopID();
    }

    if (ImGui::TreeNode("SpotLight"))
    {
        ImGui::Spacing();
        ImGui::DragFloat3("SpotLight Position - CamPos", &camera.Position.x);
        ImGui::ColorEdit3("Ambient", &spotLightAmbient.x);
        ImGui::ColorEdit3("Diffuse", &spotLightDiffuse.x);
        ImGui::ColorEdit3("Specular", &spotLightSpecular.x);

        ImGui::DragFloat("Constant", &spotLightConstant, 0.05f, 0.0f, 5.0f);
        ImGui::DragFloat("Linear", &spotLightLinear, 0.05f, 0.000f, 5.0f);
        ImGui::DragFloat("quadratic", &spotLightQuadratic, 0.05f, 0.000f, 5.0f);

        ImGui::DragFloat("cutOff", &spotLightCutOff, 1.0f, 0.0f, 50.0f);
        ImGui::DragFloat("outerCutOff", &spotLightOuterCutOff, 1.0f, 0.0f, 50.0f);

        ImGui::TextColored(ImVec4(1, 1, 0, 1), "SpotLight Stuff");
        ImGui::BeginChild("Scrolling");
        ImGui::Text("Ambient: (%.2f, %.2f, %.2f)", spotLightAmbient.x, spotLightAmbient.y, spotLightAmbient.z);
        ImGui::Text("Diffuse: (%.2f, %.2f, %.2f)", spotLightDiffuse.x, spotLightDiffuse.y, spotLightDiffuse.z);
        ImGui::Text("Specular: (%.2f, %.2f, %.2f)", spotLightSpecular.x, spotLightSpecular.y, spotLightSpecular.z);
        ImGui::Text("constant: (%.2f)", spotLightConstant);
        ImGui::Text("linear: (%.2f)", spotLightLinear);
        ImGui::Text("quadratic: (%.2f)", spotLightQuadratic);
        ImGui::Text("cutOff: (%.2f)", spotLightCutOff);
        ImGui::Text("outerCutOff: (%.2f)", spotLightOuterCutOff);
        ImGui::EndChild();

        ImGui::TreePop();
        ImGui::Spacing();
    }

    /*if (ImGui::BeginMenuBar())
    {
        if (ImGui::BeginMenu("Reset"))
        {
            if (ImGui::MenuItem("Camera..")) { camera.Position = glm::vec3(0.0f, 0.5f, 3.0f); }
            if (ImGui::MenuItem("Clear Color..")) { clearColor = glm::vec3(0.0f, 0.0f, 0.0f); }
            if (ImGui::MenuItem("Light")) { directionalLightDirection = glm::vec3(-0.2f, -1.0f, -0.3f); }
            if (ImGui::MenuItem("Floor")) { floorPosition = glm::vec3(0.0f, -0.510f, 0.0f); }
            ImGui::EndMenu();
        }
        ImGui::EndMenuBar();
    }*/

    /*
    ImGui::BeginChild("Scrolling");
    ImGui::Text("Camera Position: (%.2f, %.2f, %.2f)", camera.Position.x, camera.Position.y, camera.Position.z);
    ImGui::Text("lightColor: (%.2f, %.2f, %.2f)", lightColor.x, lightColor.y, lightColor.z);
    ImGui::Text("Directional Light Direction: (%.2f, %.2f, %.2f)", directionalLightDirection.x, directionalLightDirection.y, directionalLightDirection.z);
    ImGui::Text("Floor Position: (%.2f, %.2f, %.2f)", floorPosition.x, floorPosition.y, floorPosition.z);
    ImGui::EndChild()
    */
}

#endif // !GUI_h

