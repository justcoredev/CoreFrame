#version 330 core

struct Material{
    vec3 baseColor;
    vec3 ambient;
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};
uniform Material material;

struct DirectionalLight{
    vec3 color;
    vec3 direction;
};
uniform DirectionalLight directionalLight;

out vec4 FragColor;

in vec3 FragPos;  
in vec3 Normal;  
in vec2 TexCoords;

uniform vec3 cameraPos;

void main()
{
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(directionalLight.direction);
    vec3 viewDir = normalize(FragPos - cameraPos);

    vec3 ambient = vec3(texture2D(material.diffuse, TexCoords)) * material.ambient;
    vec3 diffuse = vec3(texture2D(material.diffuse, TexCoords)) * vec3(max(0, -dot(norm, lightDir)));
    vec3 specular = vec3(texture2D(material.specular, TexCoords)) * vec3(pow(max(0, dot(viewDir, reflect(-lightDir, norm))), material.shininess));

    vec3 final = (ambient + (diffuse + specular) * directionalLight.color) * material.baseColor;
    FragColor = vec4(final, 1.0f);
} 