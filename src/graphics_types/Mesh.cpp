#include"Mesh.hpp"

#include "GL.hpp"

Mesh::Mesh(){
    vertices = {};
    indices = {};
}

Mesh::Mesh(std::vector<float> vertices){
    this->vertices = vertices;
    this->indices = {};
}

Mesh::Mesh(std::vector<float> vertices, std::vector<unsigned int> indices){
    this->vertices = vertices;
    this->indices = indices;
}