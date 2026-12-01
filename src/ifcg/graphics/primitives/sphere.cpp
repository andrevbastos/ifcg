#include "ifcg/graphics/primitives/sphere.hpp"

namespace ifcg
{
    Sphere::Sphere(int precision, GLuint shaderID, std::shared_ptr<Texture> texture)
        : Mesh(
            Sphere::vertices(precision),
            Sphere::indices(precision),
            shaderID,
            GL_TRIANGLES,
            texture
        ) {}

    std::vector<Vertex> Sphere::vertices(int precision) {
        std::vector<Vertex> vertices;

        const float step = 1.0f / (float)precision;

        for (int i = 0; i <= precision; ++i) {
            float theta = (float)i * step * M_PIf;
            // The seam column is duplicated: same position, but s = 0 on one side and s = 1 on the other.
            for (int j = 0; j <= precision; ++j) {
                float phi = (float)j * step * 2.0f * M_PIf;
    
                float x = std::sin(theta) * std::sin(phi);
                float y = std::cos(theta);
                float z = std::sin(theta) * std::cos(phi);
    
                // Pole vertices are shifted by half a segment to center s on their triangle.
                float sOffset = 0.0f;
                if (i == 0) {
                    sOffset = -0.5f;
                } else if (i == precision) {
                    sOffset = 0.5f;
                }

                float s = ((float)j + sOffset) * step;
                float t = 1.0f - (float)i * step;

                vertices.push_back(Vertex{ x, y, z, 1.0f, 0.0f, 0.0f, 0.3f, s, t });
            }
        }    
    
        return vertices;
    }

    std::vector<GLuint> Sphere::indices(int precision) {
        std::vector<GLuint> indices;

        const GLuint stride = precision + 1;

        for (int i = 0; i < precision; ++i) {
            for (int j = 0; j < precision; ++j) {
                GLuint idx0 = i * stride + j;
                GLuint idx1 = idx0 + stride;
                GLuint idx2 = idx0 + 1;
                GLuint idx3 = idx1 + 1;
    
                // Each pole collapses one of the triangles to zero area, so it is skipped.
                if (i > 0) {
                    indices.push_back(idx0);
                    indices.push_back(idx1);
                    indices.push_back(idx2);
                }
    
                if (i < precision - 1) {
                    indices.push_back(idx2);
                    indices.push_back(idx1);
                    indices.push_back(idx3);
                }
            }
        }    

        return indices;
    }
};