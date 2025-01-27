#pragma once

#include "Player.hpp"
#include "Camera.hpp"

class Game{
public:
    static Player* player;
    static Camera* currentCamera;
};