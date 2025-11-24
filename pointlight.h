#ifndef POINTLIGHT_H
#define POINTLIGHT_H

#include <glm/glm.hpp>
#include "shader.h"

class PointLight
{
public:
    PointLight(const glm::vec3& position, const glm::vec3& color, float power);
    PointLight() : m_Position(0.0f), m_Color(1.0f) {}
    ~PointLight();

    void Bind(Shader* shader);

    glm::vec3 getPosition() const { return m_Position; }
    glm::vec3 getColor() const { return m_Color; }
    float getPower() const { return m_Power; }

    void setPosition(const glm::vec3& position) { m_Position = position; }
    void setColor(const glm::vec3& color) { m_Color = color; }
    void setPower(float power) { m_Power = power; }

private:
    glm::vec3 m_Position;
    glm::vec3 m_Color;
    float m_Power;
};

#endif // POINTLIGHT_H
