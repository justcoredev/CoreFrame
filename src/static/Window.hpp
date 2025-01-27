#pragma once

#include <iostream>

#include "GL.hpp"

#define VIEWPORT_WIDTH 800.0f
#define VIEWPORT_HEIGHT 600.0f

class Window{
public:
    static GLFWwindow* window;
    static void init();
    static void clear();
    static void swapBuffers();
    static bool shouldClose();
    static void pollEvents();
    static void terminate();
    static void mouseCallback(GLFWwindow* window, double xpos, double ypos);
};