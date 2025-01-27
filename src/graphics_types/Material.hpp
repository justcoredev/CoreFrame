#pragma once
#include <glm/glm.hpp>
#include "Shader.hpp"
#include "Texture2D.hpp"

struct Material{
    Shader shader;
    glm::vec3 baseColor;
    glm::vec3 ambient;
    Texture2D diffuse;
    Texture2D specular;
    float shininess;
    Material();
    Material(const std::string path);
};