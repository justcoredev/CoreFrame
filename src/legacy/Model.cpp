#include"Model.hpp"

#include "Game.hpp"
#include "Shader.hpp"

Model::Model(size_t verticesSize, float *vertices, size_t indicesSize, unsigned int *indices){
    this->verticesSize = verticesSize;
    this->indicesSize = indicesSize;
    this->vertices = vertices;
    this->indices = indices;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, verticesSize, vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void*)0);
    glEnableVertexAttribArray(0);

    if(indices != nullptr && indicesSize / sizeof(unsigned int) != 0){ // If indices are provided, generate ebo
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesSize, indices, GL_STATIC_DRAW);
    }

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    std::cout << "WARNING::MODEL::CLASS_USED - Model class is kinda legacy, but if you're really willing to use it, comment this warning in Model::Model.\n";
}

void Model::draw(Shader shader, glm::vec3 position, glm::vec3 rotation){
    glm::mat4 model = glm::mat4(1.0f);
    // order might be wrong
    model = glm::rotate(model, glm::radians(rotation.x), {1.0f, 0.0f, 0.0f}); // euler angles logic might be wrong
    model = glm::rotate(model, glm::radians(rotation.y), {0.0f, 1.0f, 0.0f});
    model = glm::rotate(model, glm::radians(rotation.z), {0.0f, 0.0f, 1.0f});
    model = glm::translate(model, position);

    glm::mat4 view = Game::currentCamera->getViewMatrix();
    glm::mat4 projection = glm::perspective(Game::currentCamera->fov, Game::currentCamera->aspectRatio, Game::currentCamera->near, Game::currentCamera->far);

    shader.use();
    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);

    glBindVertexArray(vao);
    
    if(ebo != 0){
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glDrawElements(GL_TRIANGLES, indicesSize / sizeof(unsigned int), GL_UNSIGNED_INT, 0);
    }else{
        // Not sure if it will work, didn't test yet
        glDrawArrays(GL_TRIANGLES, 0, verticesSize / sizeof(float));
    }

    glBindVertexArray(0);
}