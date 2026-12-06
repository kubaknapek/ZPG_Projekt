#version 330 core
in vec3 worldPosition;
in vec3 worldNormal;
in vec3 cameraPosition;

out vec4 fragColor;

uniform vec3 lightPosition;

uniform vec3 materialAmbient  = vec3(0.1);
uniform vec3 materialDiffuse  = vec3(0.385, 0.647, 0.812);
uniform vec3 materialSpecular = vec3(1.0);
uniform float shininess       = 32.0;

void main(void)
{
    vec3 lightColor = vec3(1.0, 0.0, 0.0);  

    vec3 lightDir = normalize(lightPosition - worldPosition);
    vec3 viewDir  = normalize(cameraPosition - worldPosition);
    vec3 norm     = normalize(worldNormal);

    float diff = max(dot(lightDir, norm), 0.0);
    vec3 diffuse = diff * lightColor * materialDiffuse;

    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular = spec * lightColor * materialSpecular;

    if (diff == 0.0)
        specular = vec3(0.0);

    vec3 ambient = materialAmbient;
    fragColor = vec4(ambient + diffuse + specular, 1.0);
}