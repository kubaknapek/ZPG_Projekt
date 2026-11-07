#version 330 core
in vec3 worldPosition;
in vec3 worldNormal;
in vec3 cameraPosition;

out vec4 fragColor;                                

uniform vec3 lightPosition = vec3(0.0, 0.0, 0.0);     

void main(void)
{
    
    vec3 lightDir = normalize(lightPosition - worldPosition);
    vec3 viewDir = normalize(cameraPosition - worldPosition);
    vec3 norm = normalize(worldNormal);

   
    float dotProduct = max(dot(lightDir, norm), 0.0);
    vec3 diffuse = dotProduct * vec3(0.385, 0.647, 0.812);


    vec3 reflectDir = reflect(-lightDir, norm);
    float shininess = 1;                          
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    float specularStrength = 1.0;                    
    vec3 lightColor = vec3(1.0, 1.0, 1.0);
    vec3 specular = specularStrength * spec * lightColor;

   if (dot(norm, lightDir) < 0.0) {
    specular = vec3(0.0, 0.0, 0.0);
   }

    vec3 ambient = vec3(0.1, 0.1, 0.1);
    fragColor = vec4(ambient + diffuse + specular, 1.0);

    

}
