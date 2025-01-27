#include "Debug.hpp"

#include "Shader.hpp"
#include "MeshRenderer.hpp"
#include "MeshConstructor.hpp"
#include "Game.hpp"

void Debug::print(std::string message){
    std::cout << message << std::endl;
}

void Debug::drawHorizontalGrid(){
    static bool initialized = false;
    static Shader shader = Shader("shaders/basic.vert", "shaders/basicDebugDraw.frag");
    static MeshRenderer grid;
    
    shader.setVec3("cameraPos", Game::currentCamera->position);

    if(!initialized){
        // generating grid mesh
        MeshConstructor meshc;
        for(int i = -Game::currentCamera->far; i <= Game::currentCamera->far; i++){
            meshc.addVertex(i, 0, Game::currentCamera->far + 1);
            meshc.addVertex(i, 0, -Game::currentCamera->far - 1);
        }
        for(int i = -Game::currentCamera->far; i <= Game::currentCamera->far; i++){
            meshc.addVertex(Game::currentCamera->far + 1, 0, i);
            meshc.addVertex(-Game::currentCamera->far - 1, 0, i);
        }
        Mesh mesh = meshc.generatePrimitiveMesh();
        shader.setVec4("color", {0.5f, 0.5f, 0.5f, 0.5f});
        shader.description = "Grid shader";
        grid = MeshRenderer(mesh);
        initialized = true;
    }

    grid.draw(shader, GL_LINES);
}