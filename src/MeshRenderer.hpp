#pragma once
#include <iostream>
#include <glm/glm.hpp>
#include "GL.hpp"
#include "Mesh.hpp"

class Shader;

class MeshRenderer{
public:
    GLuint vao, vbo, ebo;
    Mesh mesh;
    MeshRenderer(Mesh mesh);
    MeshRenderer();
    ~MeshRenderer();
    void draw(Shader& shader, GLenum drawMode, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);
    void draw(Shader& shader, GLenum drawMode);
};