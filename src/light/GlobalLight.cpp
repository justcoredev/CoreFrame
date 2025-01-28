#include "GlobalLight.hpp"

glm::vec3 GlobalLight::ambientColor = {0.2f, 0.2f, 0.2f};
glm::vec3 GlobalLight::skyColor = {0.192f, 0.301f, 0.475f};

glm::vec3 GlobalLight::getClearColor(){
    return skyColor * ambientColor;
}