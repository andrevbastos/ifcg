#include "ifcg/graphics/primitives/triangle.hpp"

namespace ifcg
{
    Triangle::Triangle(GLuint shaderID, std::shared_ptr<Texture> texture)
        : Mesh(
        {
            Vertex{  1.0f, -0.866f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
            Vertex{ -1.0f, -0.866f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f },
            Vertex{  0.0f,  0.866f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.5f, 1.0f }
        },
        {
            0, 1, 2
        },
        shaderID,
        GL_TRIANGLES,
        texture
    ) {}
};
