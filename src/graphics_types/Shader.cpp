#include "Shader.hpp"

#include "Debug.hpp"
#include "FileLoader.hpp"

Shader::Shader(const char* vertPath, const char* fragPath){
    int success;
    char infoLog[512];

    GLuint vertShader = glCreateShader(GL_VERTEX_SHADER);
    std::string vertSource = FileLoader::loadText(vertPath);
    const char* vertSourceC = vertSource.c_str();

    glShaderSource(vertShader, 1, &vertSourceC, nullptr);
    glCompileShader(vertShader);

    glGetShaderiv(vertShader, GL_COMPILE_STATUS, &success);
    if(!success){
        glGetShaderInfoLog(vertShader, 512, nullptr, infoLog);
        std::cerr << "ERROR: Shader: Vertex shader compilation failed:\n" << infoLog << std::endl;
    }

    GLuint fragShader = glCreateShader(GL_FRAGMENT_SHADER);
    std::string fragSource = FileLoader::loadText(fragPath);
    const char* fragSourceC = fragSource.c_str();
    glShaderSource(fragShader, 1, &fragSourceC, nullptr);
    glCompileShader(fragShader);

    glGetShaderiv(fragShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragShader, 512, NULL, infoLog);
        std::cerr << "ERROR: Shader: Fragment shader compilation failed:\n" << infoLog << std::endl;
    }

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertShader);
    glAttachShader(shaderProgram, fragShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cerr << "ERROR: Shader: Program linking failed:\n" << infoLog << std::endl;
    }

    glDeleteShader(vertShader);
    glDeleteShader(fragShader);

    this->shaderProgram = shaderProgram;
    this->description = "Default shader description " + std::string(vertPath) + std::string(fragPath);
}

Shader::Shader(){
    description = "Empty shader object";
}

Shader::~Shader(){
    std::cout << "Shader deleted: " << description << "; id: " << shaderProgram <<'\n';
    glDeleteProgram(shaderProgram);
}

void Shader::use(){
    glUseProgram(shaderProgram);
}

void Shader::setInt(const char* uniformName, int value){
    use();
    glUniform1i(glGetUniformLocation(shaderProgram, uniformName), value);
}

void Shader::setFloat(const char* uniformName, float value){
    use();
    glUniform1f(glGetUniformLocation(shaderProgram, uniformName), value);
}

void Shader::setVec3(const char* uniformName, glm::vec3 vector){
    use();
    glUniform3f(glGetUniformLocation(shaderProgram, uniformName), vector.x, vector.y, vector.z);
}

void Shader::setVec4(const char* uniformName, glm::vec4 vector){
    use();
    glUniform4f(glGetUniformLocation(shaderProgram, uniformName), vector.r, vector.g, vector.b, vector.a);
}

void Shader::setMat4(const char* uniformName, glm::mat4 matrix){
    use();
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, uniformName), 1, GL_FALSE, glm::value_ptr(matrix));
}