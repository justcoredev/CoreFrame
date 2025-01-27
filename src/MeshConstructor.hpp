#pragma once
#include <vector>
#include "GLM.hpp"
#include "Mesh.hpp"

class MeshConstructor{
    public:
    std::vector<glm::vec3> vertices;
    void addVertex(float x, float y, float z);
    Mesh generatePrimitiveMesh();
};