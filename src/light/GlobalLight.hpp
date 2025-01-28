#pragma once

#include "GLM.hpp"

class GlobalLight{
public:
    static glm::vec3 ambientColor;
    static glm::vec3 skyColor;
    static glm::vec3 getClearColor();
};