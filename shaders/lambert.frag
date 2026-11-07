#version 330 core
in vec3 worldPosition;
in vec3 worldNormal;

out vec4 fragColor;                          

uniform vec3 lightPosition = vec3(0.0, 0.0, 0.0);    

void main(void)
{
    
    vec3 lightDir = lightPosition - worldPosition;
    vec3 norm = normalize(worldNormal);

 
    float dotProduct = max(dot(normalize(lightDir), norm), 0.0);

    vec3 diffuse = dotProduct * vec3(0.385, 0.647, 0.812);
    vec3 ambient = vec3(0.1, 0.1, 0.1);

  
    fragColor = vec4(ambient + diffuse, 1.0);
}
