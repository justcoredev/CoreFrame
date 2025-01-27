#version 330 core

struct Material{
    vec3 color;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};
uniform Material material;

struct PointLight{
    vec3 color;
    vec3 position;
};
uniform PointLight light;

out vec4 FragColor;

in vec3 Normal;  
in vec3 FragPos;  

uniform vec3 cameraPos;
uniform vec3 globalLightColor;

void main()
{
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(FragPos - light.position);
    vec3 viewDir = normalize(FragPos - cameraPos);

    vec3 ambient = material.ambient * globalLightColor;
    vec3 diffuse = material.diffuse * vec3(max(0, -dot(norm, lightDir)));
    vec3 specular = material.specular * vec3(pow(max(0, dot(viewDir, reflect(-lightDir, norm))), material.shininess));

    vec3 final = (ambient + (diffuse + specular) * light.color) * material.color;
    FragColor = vec4(final, 1.0);
} 