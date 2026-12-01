#include "ifcg/graphics/primitives/triangle.hpp"

namespace ifcg
{
    Triangle::Triangle(float width, float height, GLuint shaderID, std::shared_ptr<Texture> texture)
        : Mesh(
        {
            Vertex{ width / 2.0f, -height / 2.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
            Vertex{ -width / 2.0f, -height / 2.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f },
            Vertex{ 0.0f, height / 2.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.5f, 1.0f }
        },
        {
            0, 1, 2
        },
        shaderID,
        GL_TRIANGLES,
        texture
    ) {}
};
