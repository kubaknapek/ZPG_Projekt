#version 330 core
out vec4 out_Color;

uniform vec3 materialDiffuse = vec3(0.385, 0.647, 0.812);

void main(void)
{
    out_Color = vec4(materialDiffuse, 1.0);
}