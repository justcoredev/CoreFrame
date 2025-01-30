#pragma once

#include <vector>

#define EDITOR

class Rendering{
public:
    static std::vector<float> cubeVertices; // TODO: remove when fbx loading added
    static std::vector<unsigned int> cubeIndices; // remove too
    static void init();
    static void renderWorld();
    static void renderGUI();
    static void clear();
};