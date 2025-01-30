#pragma once
#include <unordered_map>

class Input{
public:
    static std::unordered_map<int, bool> keyPressMap;
    static bool getKey(int glfwKey);
    static bool getKeyDown(int glfwKey);
};