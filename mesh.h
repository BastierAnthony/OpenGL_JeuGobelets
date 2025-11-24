#ifndef MESH_H
#define MESH_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

class Shader;
class Camera;
class Texture;

struct Mesh {
    GLuint vao = 0;
    GLuint vboPos = 0;
    GLuint vboUV  = 0;
    GLuint vboNrm = 0;
    GLsizei vertexCount = 0;

    glm::mat4 model = glm::mat4(1.0f);
    glm::vec3 color = glm::vec3(1.0f); // fallback color

    bool hasTexture = false;
    Texture* texture = nullptr;
    bool ownsTexture = false;

    void destroy();
};

// crée les VBO/VAO à partir de vecteurs CPU
void createMeshFromData(Mesh &m,
                        const std::vector<glm::vec3> &positions,
                        const std::vector<glm::vec2> &uvs,
                        const std::vector<glm::vec3> &normals);

// dessine le mesh (utilise Shader et Camera)
void drawMesh(const Mesh &m, Shader &shader, const Camera &cam);

#endif // MESH_H
