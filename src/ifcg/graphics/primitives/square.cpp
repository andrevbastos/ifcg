#include "ifcg/graphics/primitives/square.hpp"

namespace ifcg
{
    Square::Square(float width, float height, GLuint shaderID, std::shared_ptr<Texture> texture)
        : Mesh({
            Vertex{ width / 2.0f, height / 2.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f },
            Vertex{ width / 2.0f, -height / 2.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f },
            Vertex{ -width / 2.0f, -height / 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f },
            Vertex{ -width / 2.0f, height / 2.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f }
        },
        {
            0, 1, 3,
            1, 2, 3
        },
        shaderID,
        GL_TRIANGLES,
        texture
    ) {}
};
