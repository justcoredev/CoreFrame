#include "Time.hpp"

#include "GL.hpp"

float Time::time = 0.0f;
float Time::deltaTime = 0.0f;
float Time::lastFrame = 0.0f;

void Time::tick(){
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    time += deltaTime;
}