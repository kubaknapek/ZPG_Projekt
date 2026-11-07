#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 cameraPosition;
out vec3 vertexColor;

void main(void)
{
    vertexColor = color;

    vec4 pos = modelMatrix * vec4(position, 1.0);
    worldPosition = pos.xyz / pos.w;

  
    //worldNormal = normalize(normal);
    //worldNormal = normalize(mat3(modelMatrix) * normal);

    
    mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
    worldNormal = normalize(normalMatrix * normal);

    cameraPosition = (inverse(viewMatrix) * vec4(0.0, 0.0, 0.0, 1.0)).xyz;

    gl_Position = (projectionMatrix * viewMatrix * modelMatrix) * vec4(position, 1.0);
}