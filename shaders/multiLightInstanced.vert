#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 3) in vec3 instancePosition;   

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

const float bushScale = 0.55;                  

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 cameraPosition;

void main(void)
{
    
    worldPosition = position * bushScale + instancePosition;
    worldNormal = normal;

    cameraPosition = (inverse(viewMatrix) * vec4(0.0, 0.0, 0.0, 1.0)).xyz;

    gl_Position = projectionMatrix * viewMatrix * vec4(worldPosition, 1.0);
}
