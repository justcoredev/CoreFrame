#pragma once

#include <string>

class Texture2D{
public:
    unsigned int ID;
    int width, height, channels;

    Texture2D(std::string path);
    Texture2D();
    void bind(int activeTextureID);
    void bind();
};