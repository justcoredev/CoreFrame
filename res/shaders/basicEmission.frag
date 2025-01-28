#version 330 core

struct Material{
    vec3 baseColor;
    // vec3 ambient; // Do not need all of this for the emission
    // sampler2D diffuse;
    // sampler2D specular;
    // float shininess;
};
uniform Material material;

out vec4 fragColor;

void main()
{
    fragColor = vec4(material.baseColor, 1.0f);
} 