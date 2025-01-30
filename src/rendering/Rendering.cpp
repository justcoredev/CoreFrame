#include "Rendering.hpp"

#include "GL.hpp"
#include "ImGUI.hpp"

#include "Window.hpp"
#include "Game.hpp"
#include "Time.hpp"
#include "GlobalLight.hpp"
#include "Debug.hpp"

#include "Material.hpp"
#include "MeshRenderer.hpp"

std::vector<float> Rendering::cubeVertices = { // aPos, aNorm, aTexCoords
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
std::vector<unsigned int> Rendering::cubeIndices = {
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

void Rendering::init(){
    glViewport(0, 0, VIEWPORT_WIDTH, VIEWPORT_HEIGHT);
    glEnable(GL_DEPTH_TEST);  
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
#ifdef EDITOR
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(Window::window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
#endif
}

void Rendering::renderWorld(){
    static Material cubeMaterial = Material("materials/container.mat");
    static Material lightCubeMaterial = Material("materials/light.mat");

    static Mesh cubeMesh = Mesh(cubeVertices, cubeIndices);
    static MeshRenderer cube = MeshRenderer(cubeMesh);
    static MeshRenderer light = MeshRenderer(cubeMesh);

    glClearColor(GlobalLight::getClearColor().r, GlobalLight::getClearColor().g, GlobalLight::getClearColor().b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // light setup
    static glm::vec3 lightPos = {0, 2, 2};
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
}

void Rendering::renderGUI(){
#ifdef EDITOR
    static float guiSliderValue = 0.5f;

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Menu");

    ImGui::Text("FPS: %i", Time::fps);
    ImGui::DragFloat3("Player Pos", &Game::player->position.x, 0.01f);

    ImGui::Text("Press ESC to show cursor");
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
#endif
}

void Rendering::clear(){
#ifdef EDITOR
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
#endif
    Window::terminate();
}