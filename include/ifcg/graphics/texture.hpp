#pragma once

#include <optional>
#include <stdexcept>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glad/glad.h>

#include "ifcg/components/context.hpp"
#include "stb_image.h"

namespace ifcg {
    struct TextureSettings {
        GLenum wrapping = GL_REPEAT;
        glm::vec4 borderColor = glm::vec4(0.0f);
        GLenum filteringMin = GL_NEAREST;
        std::optional<GLenum> filteringMag = std::nullopt;
    };

    class Texture {
    public:
        Texture(std::string path, TextureSettings settings = { GL_REPEAT, glm::vec4(0.0f, 0.0f, 0.0f, 1.0f), GL_NEAREST, std::nullopt })
            : _settings(settings) 
        {
            int width, height, channels;
            stbi_set_flip_vertically_on_load(true);
            unsigned char *data = stbi_load(path.c_str(), &width, &height, &channels, STBI_rgb_alpha);

            if (data) {
                glGenTextures(1, &_id);
                setup();
    
                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
                glGenerateMipmap(GL_TEXTURE_2D);
            } else {
                throw std::runtime_error("Failed to load texture: " + path);
            }

            stbi_image_free(data);
        }

        ~Texture() {
            if (_id != 0 && Context::alive) {
                glDeleteTextures(1, &_id);
            }
        }

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        void bind(GLuint unit = 0) const
        {
            glActiveTexture(GL_TEXTURE0 + unit);
            glBindTexture(GL_TEXTURE_2D, _id);
        }

        void setWrappingMode(GLenum wrapping)
        {
            _settings.wrapping = wrapping;
            bind();
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, _settings.wrapping);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, _settings.wrapping);
        };

        void setBorderColor(float r, float g, float b, float a)
        {
            _settings.borderColor = glm::vec4(r, g, b, a);
            bind();
            glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, glm::value_ptr(_settings.borderColor));
        };

        void setFilteringMode(GLenum filtering, std::optional<GLenum> operation = std::nullopt)
        {
            _settings.filteringMin = filtering;
            _settings.filteringMag = operation;
            bind();
            applyFiltering();
        };

        void setup() {
            bind();

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, _settings.wrapping);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, _settings.wrapping);

            glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, glm::value_ptr(_settings.borderColor));

            applyFiltering();
        }

    private:
        // MAG does not accept mipmap filters, so the fallback drops the mipmap part of MIN.
        static GLenum magFromMin(GLenum min)
        {
            if (min == GL_LINEAR_MIPMAP_NEAREST) {
                return GL_NEAREST;
            } else if (min == GL_LINEAR_MIPMAP_LINEAR) {
                return GL_LINEAR;
            } else {
                return min;
            }
        }

        void applyFiltering() const
        {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, _settings.filteringMin);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,_settings.filteringMag.value_or(magFromMin(_settings.filteringMin)));
        }

        GLuint _id = 0;
        TextureSettings _settings;
    };
}