#include <iostream>
#include <cmath>
#include <vector>

#include "Window.hpp"
#include "Rendering.hpp"
#include "Input.hpp"
#include "Time.hpp"
#include "Player.hpp"

Player player = Player({0, 0, 3}, {-90, 0, 0});

void handleInput(GLFWwindow* window) {
    // Cursor mode

    if(Input::getKeyDown(GLFW_KEY_ESCAPE)){
        if(!player.isMouseLocked){
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); 
            player.isMouseLocked = true;
            player.firstMouse = true;
        }
        else{
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL); 
            player.isMouseLocked = false;
        }
    }

    // Fly Camera controls

    glm::vec3 projectedDirection = glm::vec3(
        cosf(glm::radians(player.camera->eulerAngles.x)), 
        0, 
        sinf(glm::radians(player.camera->eulerAngles.x)));

    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){ // W
        player.move(projectedDirection);
    }
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){ // S
        player.move(-projectedDirection);
    }
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){ // A
        player.move(glm::normalize(glm::cross(player.camera->up, projectedDirection)));
    }
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){ // D
        player.move(-glm::normalize(glm::cross(player.camera->up, projectedDirection)));
    }
    if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){ // Space
        player.move(player.camera->up);
    }
    if(glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS){ // Left Ctrl
        player.move(-player.camera->up);
    }
}

int main() {
    Window::init();
    Rendering::init();

    while(!glfwWindowShouldClose(Window::window)) {
        handleInput(Window::window);
        player.update();

        Rendering::renderWorld();
        Rendering::renderGUI();

        glfwSwapBuffers(Window::window);
        glfwPollEvents();

        Time::tick();
    }
    Rendering::clear();
    return 0;
}
