#version 330 core
in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

out vec4 fragColor;


uniform vec3 lightPosition = vec3(1.0, 0.5, 0.0);

float attenuation(float d, float c, float l, float q)
{
 
  
    float att = 1.0 / (c + l * d + q * d * d);
    return clamp(att, 0.0, 1.0);
}

void main(void)
{
    vec3 baseColor = vertexColor;             
    vec3 lightColor = vec3(1.0, 0.85, 0.3) * 3.0;  

    vec3 lightDir = normalize(lightPosition - worldPosition);
    vec3 norm = normalize(worldNormal);

    float dotProduct = max(dot(lightDir, norm), 0.0);
    vec3 diffuse = dotProduct * baseColor * lightColor;
    vec3 ambient = 0.03 * baseColor;              

    float dist = length(lightPosition - worldPosition);
    float att = attenuation(dist, 1.0, 0.7, 1.8);     

    fragColor = vec4(ambient + att * diffuse, 1.0);
}
