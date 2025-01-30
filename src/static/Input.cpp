#include "Input.hpp"
#include "Window.hpp"

std::unordered_map<int, bool> Input::keyPressMap = {};

bool Input::getKey(int glfwKey){
    return glfwGetKey(Window::window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
}

bool Input::getKeyDown(int glfwKey){
    if(!keyPressMap[glfwKey] && glfwGetKey(Window::window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        keyPressMap[glfwKey] = true;
        return true;
    }
    else if(glfwGetKey(Window::window, GLFW_KEY_ESCAPE) == GLFW_RELEASE){
        keyPressMap[glfwKey] = false;
    }
    return false;
}