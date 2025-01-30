#include "Material.hpp"

#include "GlobalLight.hpp"
#include "FileLoader.hpp"

Material::Material(){
    shader = Shader();
    baseColor = {1, 1, 1};
    ambient = GlobalLight::ambientColor;
    diffuse = Texture2D();
    specular = Texture2D();
    normal = Texture2D();
    shininess = 0;
}

Material::Material(const std::string path){
    json j = FileLoader::loadJson(path);

    // Shader setup
    std::string vertexPath = j["vertexShader"].get<std::string>();
    std::string fragmentPath = j["fragmentShader"].get<std::string>();
    const char* cvertexPath = vertexPath.c_str();
    const char* cfragmentPath = fragmentPath.c_str();

    shader = Shader(cvertexPath, cfragmentPath);

    // Textures setup
    std::string diffuseTexPath = j["diffuseTexture"].get<std::string>();
    std::string specularTexPath = j["specularTexture"].get<std::string>();
    std::string normalTexPath = j["normalTexture"].get<std::string>();
    if(diffuseTexPath != "") diffuse = Texture2D(j["diffuseTexture"].get<std::string>());
    if(specularTexPath != "") specular = Texture2D(j["specularTexture"].get<std::string>());
    if(normalTexPath != "") normal = Texture2D(j["normalTexture"].get<std::string>());
    
    if(diffuseTexPath != ""){
        shader.setInt("material.diffuse", 0);
        diffuse.bind(0);
    }

    if(specularTexPath != ""){
        shader.setInt("material.specular", 1);
        specular.bind(1);
    }

    if(normalTexPath != ""){
        shader.setInt("material.normal", 2);
        normal.bind(2);
    }

    // Everything-else setup
    baseColor = {j["baseColor"]["r"].get<float>(), j["baseColor"]["g"].get<float>(), j["baseColor"]["b"].get<float>()};
    ambient = GlobalLight::ambientColor;
    shininess = j["shininess"].get<float>();

    shader.setVec3("material.baseColor", baseColor);
    shader.setVec3("material.ambient", ambient);
    shader.setFloat("material.shininess", shininess);
}