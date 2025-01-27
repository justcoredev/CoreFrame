#include "MeshRenderer.hpp"

#include "GL.hpp"
#include "Game.hpp"
#include "Shader.hpp"

MeshRenderer::MeshRenderer(Mesh mesh){
    this->mesh = mesh;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(float), mesh.vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8, (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8, (void*)(sizeof(float) * 3));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 8, (void*)(sizeof(float) * 6));
    glEnableVertexAttribArray(2);

    // If indices are provided, generate ebo
    if(mesh.indices.size() > 0 && mesh.indices.size() != 0){ 
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.indices.size() * sizeof(unsigned int), mesh.indices.data(), GL_STATIC_DRAW);
    }

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

MeshRenderer::MeshRenderer(){
    this->mesh = {{}, {}};
}

MeshRenderer::~MeshRenderer(){
    // glDeleteVertexArrays(1, &vao);
    // glDeleteBuffers(1, &vbo);
    // glDeleteBuffers(1, &ebo);
}

void MeshRenderer::draw(Shader& shader, GLenum drawMode, glm::vec3 position, glm::vec3 rotation, glm::vec3 scale){
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::rotate(model, glm::radians(rotation.x), {1.0f, 0.0f, 0.0f}); // euler angles logic might be wrong
    model = glm::rotate(model, glm::radians(rotation.y), {0.0f, 1.0f, 0.0f});
    model = glm::rotate(model, glm::radians(rotation.z), {0.0f, 0.0f, 1.0f});
    model = glm::scale(model, scale);

    glm::mat4 view = Game::currentCamera->getViewMatrix();
    glm::mat4 projection = glm::perspective(Game::currentCamera->fov, Game::currentCamera->aspectRatio, Game::currentCamera->near, Game::currentCamera->far);

    shader.use();
    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);

    shader.setVec3("cameraPos", Game::currentCamera->position);

    glBindVertexArray(vao);
    
    if(mesh.indices.size() > 0){
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glDrawElements(drawMode, mesh.indices.size(), GL_UNSIGNED_INT, 0);
    }
    else{
        glDrawArrays(drawMode, 0, mesh.vertices.size() / 3);
    }

    glBindVertexArray(0);
}

void MeshRenderer::draw(Shader& shader, GLenum drawMode){
    draw(shader, drawMode, {0, 0, 0}, {0, 0, 0}, {1, 1, 1});
}