#ifndef VERTEXBUFFER_H
#define VERTEXBUFFER_H

#include <vector>
#include "glm/glm.hpp"

class VertexBuffer
{
private:
    unsigned int m_rendererID;
    unsigned int size;
    unsigned int count;
public:
    VertexBuffer(const std::vector<glm::vec3> &data);
    VertexBuffer(const void* data, unsigned int size); // Constructeur sphere

    virtual ~VertexBuffer();

    void Bind(int index) const;
    void Bind() const;
    void Unbind() const;
    unsigned int getSize() const;
    unsigned int getCount() const;
};

#endif // VERTEXBUFFER_H
