#pragma once
#include <iostream>

struct Image{
    unsigned char* data;
    int width, height, channels;

    ~Image(){
        delete[] data;
    }
};