#include "MeshConstructor.hpp"

void MeshConstructor::addVertex(float x, float y, float z){
    vertices.push_back({x, y, z});
}

Mesh MeshConstructor::generatePrimitiveMesh(){
    std::vector<float> realVertices = {};

    // Generating normals
    std::vector<glm::vec3> normals = {};
    for(int i = 0; i < vertices.size(); i+=3){
        glm::vec3 normal = glm::normalize(glm::cross(vertices[i + 2] - vertices[i], vertices[i + 1] - vertices[i]));
        normals.push_back(normal);
    }

    // Construct vertices out of positions and normals
    for(int i = 0; i < vertices.size(); i++){
        // aPos
        realVertices.push_back(vertices[i].x);
        realVertices.push_back(vertices[i].y);
        realVertices.push_back(vertices[i].z);
        // aNorm
        realVertices.push_back(normals[(int)(i / 3)].x);
        realVertices.push_back(normals[(int)(i / 3)].y);
        realVertices.push_back(normals[(int)(i / 3)].z);
        // aTexCoords
        realVertices.push_back(0);
        realVertices.push_back(0);
    }

    return Mesh(realVertices);
}