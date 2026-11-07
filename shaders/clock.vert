#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec3 color;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);
uniform vec3 clockAngles = vec3(0.0);
out vec3 vertexColor;

const vec3 GRAY_COLOR   = vec3(0.584, 0.584, 0.584);   
const vec3 MINT_COLOR   = vec3(0.592, 0.835, 0.800);  
const vec3 HOUR_COLOR   = vec3(0.0, 0.0, 0.0);        
const vec3 MINUTE_COLOR = vec3(0.0, 0.0, 0.0);        
const vec3 SECOND_COLOR = vec3(0.918, 0.200, 0.137);  

void main()
{
    vec3 pos = position;
    vec3 c = color;
    float angle = 0.0;

  
    if (color == vec3(0.0, 0.0, 0.0)) c = GRAY_COLOR;    
    if (color == vec3(1.0, 1.0, 0.0)) c = MINT_COLOR;     
    if (color == vec3(0.0, 0.0, 1.0)) { 
        c = HOUR_COLOR;   angle = clockAngles.x;
    }   
    if (color == vec3(0.0, 1.0, 0.0)) 
    { 
    c = MINUTE_COLOR; angle = clockAngles.y;
    }   
    if (color == vec3(1.0, 0.0, 0.0)) {
    c = SECOND_COLOR; angle = clockAngles.z;
    }  

  
    float cos = cos(-angle);
    float sin = sin(-angle);
    pos.xy = vec2(cos * pos.x - sin * pos.y, sin * pos.x + cos * pos.y);

    vertexColor = c;
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(pos, 1.0);
}