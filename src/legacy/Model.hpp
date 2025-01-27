#pragma once

#include <iostream>

#include "GLM.hpp"
#include "GL.hpp"

class Shader;

class Model{
public:
    GLuint vao, vbo, ebo;
    size_t verticesSize, indicesSize;
    float *vertices; 
    unsigned int *indices;
    Model(size_t verticesSize, float *vertices, size_t indicesSize, unsigned int *indices);
    void draw(Shader shader, glm::vec3 position, glm::vec3 rotation);
};