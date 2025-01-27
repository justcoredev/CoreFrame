#include "Camera.hpp"

Camera::Camera(){
    position = {0.0f, 0.0f, 0.0f};
    eulerAngles = {0.0f, 0.0f, 0.0f};
    up = {0.0f, 1.0f, 0.0f};
}

Camera::Camera(glm::vec3 position, glm::vec3 eulerAngles, glm::vec3 up){
    this->position = position;
    this->eulerAngles = eulerAngles;
    this->up = up;
}

void Camera::update(){
    direction = glm::vec3(
            cosf(glm::radians(eulerAngles.x)) * cosf(glm::radians(eulerAngles.y)),
            sinf(glm::radians(eulerAngles.y)),
            sinf(glm::radians(eulerAngles.x)) * cosf(glm::radians(eulerAngles.y))
    );
}

glm::vec3 Camera::getDirection(){
    return direction;
}

glm::mat4 Camera::getViewMatrix(){
    return glm::lookAt(position, position + direction, up);
}