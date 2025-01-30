#pragma once
#include "GLM.hpp"
#include "Shader.hpp"
#include "Texture2D.hpp"

struct Material{
    Shader shader;
    glm::vec3 baseColor;
    glm::vec3 ambient;
    Texture2D diffuse;
    Texture2D specular;
    Texture2D normal;
    float shininess;
    Material();
    Material(const std::string path);
};