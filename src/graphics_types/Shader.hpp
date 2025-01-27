#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>

#include "GL.hpp"

class Shader{
public:
    unsigned int shaderProgram;
    std::string description;

    Shader(const char* vertPath, const char* fragPath);
    Shader();
    ~Shader();

    void use();

    void setInt(const char* uniformName, int value);
    void setFloat(const char* uniformName, float value);
    void setVec3(const char* uniformName, glm::vec3 vector);
    void setVec4(const char* uniformName, glm::vec4 vector);
    void setMat4(const char* uniformName, glm::mat4 matrix);

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept : shaderProgram(other.shaderProgram), description(other.description){
        other.shaderProgram = 0;
    }

    Shader& operator=(Shader&& other) noexcept {
        if(this != &other){
            // Clean myself up before new data assignment
            if(shaderProgram) glDeleteProgram(shaderProgram);
            // New data assignment from the other
            shaderProgram = other.shaderProgram;
            description = std::move(other.description);
            // We don't need that temp other anymore, we clean it up
            other.shaderProgram = 0;
        }
        return *this;
    }
};