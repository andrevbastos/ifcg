#version 330 core
out vec4 FragColor;

in vec4 ourColor;
in vec2 TexCoord;

uniform sampler2D ourTexture;
uniform bool hasTexture;

void main()
{
    FragColor = hasTexture ? texture(ourTexture, TexCoord) : ourColor;
}