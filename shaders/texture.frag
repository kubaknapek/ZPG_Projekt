#version 330
in vec2 uvCoord;
out vec4 FragColor;

uniform sampler2D textureUnitID;

void main()
{
    FragColor = texture(textureUnitID, uvCoord);
}