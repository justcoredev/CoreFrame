#include "Player.hpp"

#include "Time.hpp"
#include "Game.hpp"

Player::Player(glm::vec3 position, glm::vec3 eulerAngles){
    this->position = position;
    this->eulerAngles = eulerAngles;
    camera = new Camera(position, eulerAngles, {0.0f, 1.0f, 0.0f});

    Game::player = this;
    Game::currentCamera = camera;
}

void Player::update(){
    camera->position = position;
    camera->update();
}

void Player::move(glm::vec3 dir){
    position += dir * walkingSpeed * Time::deltaTime;
}

void Player::onMousePositionChange(double xpos, double ypos){
    if(!isMouseLocked) return;

    if(firstMouse){
        lastMouseX = xpos;
        lastMouseY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastMouseX;
    float yoffset = ypos - lastMouseY;

    lastMouseX = xpos;
    lastMouseY = ypos;

    camera->eulerAngles.x += xoffset * mouseSensitivity;
    camera->eulerAngles.y -= yoffset * mouseSensitivity;

    if (camera->eulerAngles.y > 89.0f) camera->eulerAngles.y = 89.0f;
    if (camera->eulerAngles.y < -89.0f) camera->eulerAngles.y = -89.0f;
}