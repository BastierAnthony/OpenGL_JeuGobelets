#include "mesh.h"
#include "shader.h"
#include "camera.h"
#include "texture.h"
#include <iostream>

void createMeshFromData(Mesh &m,
                        const std::vector<glm::vec3> &positions,
                        const std::vector<glm::vec2> &uvs,
                        const std::vector<glm::vec3> &normals)
{
    m.vertexCount = static_cast<GLsizei>(positions.size());

    glGenVertexArrays(1, &m.vao);
    glBindVertexArray(m.vao);

    // positions
    glGenBuffers(1, &m.vboPos);
    glBindBuffer(GL_ARRAY_BUFFER, m.vboPos);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(glm::vec3),
                 positions.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0); // layout location 0 => position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    // uvs (optionnel)
    if (!uvs.empty()) {
        glGenBuffers(1, &m.vboUV);
        glBindBuffer(GL_ARRAY_BUFFER, m.vboUV);
        glBufferData(GL_ARRAY_BUFFER, uvs.size() * sizeof(glm::vec2),
                     uvs.data(), GL_STATIC_DRAW);
        glEnableVertexAttribArray(1); // layout location 1 => uv
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
        m.hasTexture = true;
    } else {
        glDisableVertexAttribArray(1);
    }

    // normales (optionnel)
    if (!normals.empty()) {
        glGenBuffers(1, &m.vboNrm);
        glBindBuffer(GL_ARRAY_BUFFER, m.vboNrm);
        glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(glm::vec3),
                     normals.data(), GL_STATIC_DRAW);
        glEnableVertexAttribArray(2); // layout location 2 => normal
        glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    } else {
        glDisableVertexAttribArray(2);
    }

    // cleanup
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void drawMesh(const Mesh &m, Shader &shader, const Camera &cam)
{
    if (m.vertexCount == 0 || m.vao == 0) return;

    // calculer MVP depuis la camera et la matrice modèle du mesh
    glm::mat4 v = cam.getViewMatrix();
    glm::mat4 p = cam.getProjectionMatrix();
    glm::mat4 mvp = p * v * m.model;

    shader.Bind();
    shader.setUniformMat4f("MVP", mvp);
    shader.setUniformMat4f("Model", m.model);

    if (m.hasTexture && m.texture) {
        glActiveTexture(GL_TEXTURE0);
        m.texture->Bind(0);
        shader.setUniform1i("textureSampler", 0);
        shader.setUniform1i("useTexture", 1);
    } else {
        shader.setUniform1i("useTexture", 0);
    }

    glBindVertexArray(m.vao);
    glDrawArrays(GL_TRIANGLES, 0, m.vertexCount);
    glBindVertexArray(0);

    if (m.hasTexture && m.texture) {
        m.texture->Unbind();
    }
}

void Mesh::destroy()
{
    if (vboPos) { glDeleteBuffers(1, &vboPos); vboPos = 0; }
    if (vboUV)  { glDeleteBuffers(1, &vboUV);  vboUV  = 0; }
    if (vboNrm) { glDeleteBuffers(1, &vboNrm); vboNrm = 0; }
    if (vao)    { glDeleteVertexArrays(1, &vao); vao = 0; }

    if (ownsTexture && texture) {
        delete texture;
        texture = nullptr;
        ownsTexture = false;
    } else {
        texture = nullptr;
    }
    vertexCount = 0;
}
