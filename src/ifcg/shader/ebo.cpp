#include "ifcg/shader/ebo.hpp"
#include "ifcg/components/context.hpp"

namespace ebo
{
    EBO::EBO(const std::vector<GLuint>& indices)
    {
        glGenBuffers(1, &ID);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);
        GLCheckError();
    }

    EBO::~EBO()
    {
        if (ifcg::Context::alive) {
            glDeleteBuffers(1, &ID);
        }
    }

    void EBO::bind()
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
    }

    void EBO::unbind()
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }
}