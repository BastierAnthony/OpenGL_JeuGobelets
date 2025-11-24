#ifndef USERINTERFACE_H
#define USERINTERFACE_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <string>
#include "glm/glm.hpp"

class PointLight;
class Shader;
class Object;

class UserInterface {
public:
    UserInterface();
    UserInterface(PointLight* pl,
                  float* p_speed,
                  float* p_arcHeight,
                  Object* optionalObject,
                  GLFWwindow* window);
    ~UserInterface();

    void Bind(Shader* shader);

    void Draw();

    void Addlog(std::string ligne);

private:
    PointLight* m_pl;
    Object* m_o;
    glm::vec3 m_ambiantLightColor;

    float* m_pSpeed;
    float* m_pArcHeight;
    float* m_pRandomness;
    std::vector<std::string> m_logs;
};


#endif // USERINTERFACE_H
