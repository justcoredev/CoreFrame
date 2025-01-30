#include "Time.hpp"

#include "GL.hpp"

float Time::time = 0.0f;
float Time::deltaTime = 0.0f;
float Time::lastFrame = 0.0f;
int Time::fps = 0;

void Time::tick(){
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    time += deltaTime;
    fps = (int)(1.0f / deltaTime);
}