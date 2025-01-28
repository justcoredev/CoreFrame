#include <iostream>
#include <cmath>
#include <vector>

#include "GLM.hpp"

#include "Window.hpp"
#include "Time.hpp"
#include "FileLoader.hpp"
#include "Shader.hpp"
#include "Texture2D.hpp"
#include "Player.hpp"
#include "MeshRenderer.hpp"
#include "Debug.hpp"
#include "GlobalLight.hpp"

#include"Material.hpp"

std::vector<float> vertices = { // aPos, aNorm, aTexCoords
    // Front face
    -0.5f, -0.5f,  0.5f,    0,  0,  1,    0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    0,  0,  1,    1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    0,  0,  1,    1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,    0,  0,  1,    0.0f, 1.0f,

    // Back face
    -0.5f, -0.5f, -0.5f,    0,  0, -1,    1.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    0,  0, -1,    0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    0,  0, -1,    0.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,    0,  0, -1,    1.0f, 1.0f,

    // Left face
    -0.5f, -0.5f, -0.5f,   -1,  0,  0,    0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,   -1,  0,  0,    1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,   -1,  0,  0,    1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,   -1,  0,  0,    0.0f, 1.0f,

    // Right face
     0.5f, -0.5f, -0.5f,    1,  0,  0,    1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    1,  0,  0,    0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1,  0,  0,    0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,    1,  0,  0,    1.0f, 1.0f,

    // Top face
    -0.5f,  0.5f, -0.5f,    0,  1,  0,    0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,    0,  1,  0,    0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    0,  1,  0,    1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    0,  1,  0,    1.0f, 1.0f,

    // Bottom face
    -0.5f, -0.5f, -0.5f,    0, -1,  0,    0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,    0, -1,  0,    0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,    0, -1,  0,    1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,    0, -1,  0,    1.0f, 0.0f
};

std::vector<unsigned int> indices = {
    // Front face
    0, 1, 2, 2, 3, 0,
    // Back face
    4, 5, 6, 6, 7, 4,
    // Left face
    8, 9, 10, 10, 11, 8,
    // Right face
    12, 13, 14, 14, 15, 12,
    // Top face
    16, 17, 18, 18, 19, 16,
    // Bottom face
    20, 21, 22, 22, 23, 20
};

Player player = Player({0, 0, 3}, {-90, 0, 0});

void handleInput(GLFWwindow* window) {
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){ // Quit
        glfwSetWindowShouldClose(window, true);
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

    srand(0);

    glViewport(0, 0, VIEWPORT_WIDTH, VIEWPORT_HEIGHT);
    glEnable(GL_DEPTH_TEST);  
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Material cubeMaterial = Material("materials/container.mat");
    Material lightCubeMaterial = Material("materials/light.mat");

    Mesh cubeMesh = Mesh(vertices, indices);
    MeshRenderer cube = MeshRenderer(cubeMesh);
    MeshRenderer light = MeshRenderer(cubeMesh);

    while(!glfwWindowShouldClose(Window::window)) {
        handleInput(Window::window);
        player.update();

        glClearColor(GlobalLight::getClearColor().r, GlobalLight::getClearColor().g, GlobalLight::getClearColor().b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // light setup
        glm::vec3 lightPos = {0, 2, 2};
        light.draw(lightCubeMaterial.shader, GL_TRIANGLES, lightPos, {0, 0, 0}, {0.25f, 0.25f, 0.25f});

        // cubes setup
        cubeMaterial.shader.setVec3("directionalLight.direction", {0, -1, -1});
        cubeMaterial.shader.setVec3("directionalLight.color", {1, 1, 1});
        cubeMaterial.shader.setVec3("pointLight.position", lightPos);
        cubeMaterial.shader.setVec3("pointLight.color", {1, 1, 1});

        cube.draw(cubeMaterial.shader, GL_TRIANGLES, {0, 0, 0}, {0, 0, 0}, {1, 1, 1});
        cube.draw(cubeMaterial.shader, GL_TRIANGLES, {-3, 2, 0.5f}, {15, 30, 45}, {1, 1, 1});
        cube.draw(cubeMaterial.shader, GL_TRIANGLES, {1, 2.5f, -2}, {45, 30, -45}, {1, 1, 1});
        
        // debug
        Debug::drawHorizontalGrid();

        glfwSwapBuffers(Window::window);
        glfwPollEvents();

        Time::tick();
    }

    glfwTerminate();
    return 0;
}
