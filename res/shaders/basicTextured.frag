#version 330 core

struct Material{
    vec3 baseColor;
    vec3 ambient;
    sampler2D diffuse;
    sampler2D specular;
    sampler2D normal;
    float shininess;
};
uniform Material material;

struct DirectionalLight{
    vec3 color;
    vec3 direction;
};
uniform DirectionalLight directionalLight;

struct PointLight{
    vec3 color;
    vec3 position;
};
uniform PointLight pointLight;

out vec4 FragColor;

in vec3 FragPos;  
in vec3 Normal;  
in vec2 TexCoords;

uniform vec3 cameraPos;

void main()
{
    vec3 norm = Normal * normalize(2 * texture2D(material.normal, TexCoords).rgb - 1.0) * vec3(1, 1, 1);
    vec3 directionalLightDir = normalize(directionalLight.direction);
    vec3 pointLightDir = normalize(FragPos - pointLight.position);
    vec3 viewDir = normalize(FragPos - cameraPos);

    vec3 ambient = vec3(texture2D(material.diffuse, TexCoords)) * material.ambient;

    vec3 diffuse = vec3(texture2D(material.diffuse, TexCoords)) * (
        //vec3(max(0, -dot(norm, directionalLightDir))) * directionalLight.color +
        vec3(max(0, -dot(norm, pointLightDir))) * pointLight.color
    );

    vec3 specular = vec3(texture2D(material.specular, TexCoords)) * (
        //vec3(pow(max(0, dot(viewDir, reflect(-directionalLightDir, norm))), material.shininess)) * directionalLight.color +
        vec3(pow(max(0, dot(viewDir, reflect(-pointLightDir, norm))), material.shininess)) * pointLight.color
    );

    vec3 final = (ambient + diffuse + specular) * material.baseColor;
    FragColor = vec4(final, 1.0f);
} 