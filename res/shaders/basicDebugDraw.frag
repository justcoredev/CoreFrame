#version 330 core

out vec4 FragColor;

uniform vec3 cameraPos;
uniform vec4 color;

in vec3 FragPos;

void main()
{
    // TODO: get rid of the hardcoding
    FragColor = color * vec4(1, 1, 1, min(1, 0.5/(distance(cameraPos, FragPos) * 0.2)));
} 