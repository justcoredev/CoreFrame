#pragma once

#include<vector>

struct Mesh{
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    Mesh();
    Mesh(std::vector<float> vertices);
    Mesh(std::vector<float> vertices, std::vector<unsigned int> indices);
    void draw();
};