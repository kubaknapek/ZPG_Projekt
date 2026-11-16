#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 uv;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);
out vec2 uvCoord;

out vec3 worldPosition;
out vec3 worldNormal;

void main()
{
    uvCoord = uv;
    vec4 pos = modelMatrix * vec4(position, 1.0);
    worldPosition = pos.xyz / pos.w;

    mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
    worldNormal = normalize(normalMatrix * normal);

    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
}
