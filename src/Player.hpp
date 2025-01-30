#pragma once
#include "GLM.hpp"
#include "Camera.hpp"

class Player{
public:
    glm::vec3 position;
    glm::vec3 eulerAngles; // yaw, pitch, roll

    float walkingSpeed = 3.0f;
    float mouseSensitivity = 0.1f;
    bool isMouseLocked = true;
    bool firstMouse = true;

    Camera* camera;

    Player(glm::vec3 position, glm::vec3 eulerAngles);
    ~Player(){delete camera;}

    void update();
    void move(glm::vec3 dir);
    void onMousePositionChange(double xpos, double ypos);

private:
    float lastMouseX;
    float lastMouseY;
};