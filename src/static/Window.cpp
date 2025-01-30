#include "Window.hpp"

#include "Game.hpp"

GLFWwindow* Window::window = nullptr;

void Window::init(){
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW!" << std::endl;
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(VIEWPORT_WIDTH, VIEWPORT_HEIGHT, "Cavegame", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window!" << std::endl;
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(window);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); 
    glfwSetCursorPosCallback(window, mouseCallback); 
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD!" << std::endl;
        return;
    } 
}

void Window::terminate(){
    glfwDestroyWindow(window);
    glfwTerminate();
}

void Window::mouseCallback(GLFWwindow* window, double xpos, double ypos){
    Game::player->onMousePositionChange(xpos, ypos);
}