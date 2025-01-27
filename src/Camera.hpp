#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Window.hpp"

class Camera{
public:
    float fov = 45.0f;
    float near = 0.1f;
    float far = 100.0f;
    float aspectRatio = VIEWPORT_WIDTH / VIEWPORT_HEIGHT;

    glm::vec3 position;
    glm::vec3 eulerAngles;
    glm::vec3 up;

    Camera();
    Camera(glm::vec3 position, glm::vec3 eulerAngles, glm::vec3 up);

    void update();

    glm::vec3 getDirection();
    glm::mat4 getViewMatrix();

private:
    glm::vec3 direction;
};