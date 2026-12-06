#version 330 core
#define MAX_LIGHTS 16

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 cameraPosition;

out vec4 fragColor;

struct light
{
    vec4 position;
    vec4 diffuse;
    vec4 specular;
    vec3 direction;
    int type;           
    float cutoff;  
    float innerCutoff;
};

uniform light lights[MAX_LIGHTS];
uniform int numberOfLights = 0;

uniform vec3 materialAmbient  = vec3(0.2);
uniform vec3 materialDiffuse  = vec3(0.7);
uniform vec3 materialSpecular = vec3(1.0);
uniform float shininess       = 32.0;

void main(void)
{
    vec3 norm = normalize(worldNormal);
    vec3 viewDir = normalize(cameraPosition - worldPosition);

    vec3 result = vec3(0.1) * materialAmbient;

    for (int i = 0; i < min(numberOfLights, MAX_LIGHTS); i++)
    {
        vec3 lightDir;
        float attenuation = 1.0;

        // Directional light
        if (lights[i].type == 1)               
        {
            lightDir = normalize(-lights[i].direction);
        }

    
        else                                       
        {
            // Point light
            vec3 lightVec = lights[i].position.xyz - worldPosition;
            float dist = length(lightVec);
            lightDir = lightVec / dist;
            //f = 1 / (kc + kl·d + kq·d²) https://wiki.ogre3d.org/-Point+Light+Attenuation
            attenuation = 1.0 / (1.0 + 0.22 * dist + 0.20 * dist * dist);

           // Reflector light
           if (lights[i].type == 2)                 
             {
                float dotLF = dot(lightDir, normalize(-lights[i].direction));
                // ( dotLF - alpha ) / ( beta - alpha );
                float intens = clamp((dotLF - lights[i].cutoff) / (lights[i].innerCutoff - lights[i].cutoff), 0.0, 1.0);
                if (intens <= 0.0)
                   continue;                         
          attenuation *= intens;
        }
        }

        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = diff * lights[i].diffuse.rgb * materialDiffuse;

        vec3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);

        vec3 specular = spec * lights[i].specular.rgb * materialSpecular;
        if (diff == 0.0)
            specular = vec3(0.0);

        result += attenuation * (diffuse + specular);
    }

    fragColor = vec4(result, 1.0);
}