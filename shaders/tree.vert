#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;
out vec3 cameraPosition;

void main()
{
   
    if (gl_VertexID > 36443)
        vertexColor = vec3(0.1, 0.7, 0.1);
    else
        vertexColor = vec3(0.4, 0.25, 0.1);

    vec4 pos = modelMatrix * vec4(position, 1.0);
    worldPosition = pos.xyz / pos.w;

    mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
    worldNormal = normalize(normalMatrix * normal);

    cameraPosition = vec3(inverse(viewMatrix)*vec4(0.0,0.0,0.0,1.0));

    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
}
