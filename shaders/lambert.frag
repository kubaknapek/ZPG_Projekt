#version 330 core
in vec3 worldPosition;
in vec3 worldNormal;

out vec4 fragColor;

uniform vec3 lightPosition;

uniform vec3 materialAmbient = vec3(0.1, 0.1, 0.1);
uniform vec3 materialDiffuse = vec3(0.385, 0.647, 0.812);

void main(void)
{
    vec3 lightDir = lightPosition - worldPosition;
    vec3 norm = normalize(worldNormal);
   // vec3 lightColor = vec3(1.0, 0.0, 0.0); 

    float dotProduct = max(dot(normalize(lightDir), norm), 0.0);

    vec3 diffuse = dotProduct  * materialDiffuse;
    vec3 ambient = materialAmbient;

    //I_diffuse = I_d · r_d · max(0, n̂ · l̂)
    fragColor = vec4(ambient + diffuse, 1.0);
}