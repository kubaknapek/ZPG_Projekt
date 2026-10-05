#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;

uniform vec3 translation = vec3(0.0, 0.0, 0.0); // posun
uniform vec3 scaling     = vec3(1.0, 1.0, 1.0); // zmena meritka
uniform vec3 rotation    = vec3(0.0, 0.0, 0.0); // uhly v radianech kolem os X, Y, Z

out vec3 vertexNormal;

void main()
{
    vec3 p = position;

    // 1) rotace (proti smeru hodinovych rucicek), zadne matice
    // kolem osy X
    float cx = cos(rotation.x);
    float sx = sin(rotation.x);
    p = vec3(p.x,
             cx * p.y - sx * p.z,
             sx * p.y + cx * p.z);

    // kolem osy Y
    float cy = cos(rotation.y);
    float sy = sin(rotation.y);
    p = vec3( cy * p.x + sy * p.z,
              p.y,
             -sy * p.x + cy * p.z);

    // kolem osy Z
    float cz = cos(rotation.z);
    float sz = sin(rotation.z);
    p = vec3(cz * p.x - sz * p.y,
             sz * p.x + cz * p.y,
             p.z);

    // 2) zmena meritka
    p = p * scaling;

    // 3) posun
    gl_Position = vec4(p + translation, 1.0);

    vertexNormal = normal;
}
