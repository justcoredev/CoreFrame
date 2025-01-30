#pragma once

class Time{
public:
    static float time;
    static float deltaTime;
    static float lastFrame;
    static int fps;
    static void tick();
};