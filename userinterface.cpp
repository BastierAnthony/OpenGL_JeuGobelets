#include "userinterface.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <glm/gtc/type_ptr.hpp>

#include "pointlight.h"
#include "shader.h"
#include "object.h" // si tu gères rotation / autres propriétés (optional)

#include <iostream>

UserInterface::UserInterface()
    : m_pl(nullptr), m_o(nullptr), m_ambiantLightColor(1.0f,1.0f,1.0f),
    m_pSpeed(nullptr), m_pArcHeight(nullptr)
{

}

UserInterface::UserInterface(PointLight* pl,
                             float* p_speed,
                             float* p_arcHeight,
                             Object* optionalObject,
                             GLFWwindow* window)
    : m_pl(pl), m_o(optionalObject),
    m_ambiantLightColor(1.0f,1.0f,1.0f),
    m_pSpeed(p_speed), m_pArcHeight(p_arcHeight)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    const char* glsl_version = "#version 330 core";
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);
}

UserInterface::~UserInterface()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void UserInterface::Bind(Shader* shader)
{
    if (!shader) return;

    shader->Bind();
    shader->setUniform3fv("ambientLight", m_ambiantLightColor);
}

void UserInterface::Draw()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Contrôle de la scène");

    float amb[3] = { m_ambiantLightColor.r, m_ambiantLightColor.g, m_ambiantLightColor.b };
    if (ImGui::ColorEdit3("Couleur ambiente", amb)) {
        m_ambiantLightColor = glm::vec3(amb[0], amb[1], amb[2]);
    }

    if (m_pSpeed) {
        ImGui::SliderFloat("Vitesse", m_pSpeed, 1.0f, 6.0f, "vitesse = %.2f");
    }
    if (m_pArcHeight) {
        ImGui::SliderFloat("Hauteur trajectoire", m_pArcHeight, 0.0f, 1.0f, "arc = %.2f");
    }


    ImGui::Separator();

    ImGui::Text("Bienvenue dans le jeu des gobelets ! (Bonneteau pour les intimes ;) )");
    for (const auto& ligne : m_logs) {
        ImGui::Text("%s", ligne.c_str());
    }

    ImGui::End();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void UserInterface::Addlog(std::string ligne) {
    m_logs.push_back(ligne);
}
