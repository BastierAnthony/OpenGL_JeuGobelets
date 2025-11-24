#include "pointlight.h"

PointLight::PointLight(const glm::vec3& position, const glm::vec3& color, float power)
    : m_Position(position), m_Color(color), m_Power(power)
{
}

PointLight::~PointLight()
{
}

void PointLight::Bind(Shader* shader)
{
    shader->Bind();
    shader->setUniform3fv("lightPosition_worldspace", m_Position);
    shader->setUniform3fv("lightColor", m_Color);
    shader->setUniform1f("lightPower", m_Power);
}
