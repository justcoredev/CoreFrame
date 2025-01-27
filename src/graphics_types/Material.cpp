#include "Material.hpp"

#include "GlobalLight.hpp"
#include "FileLoader.hpp"

Material::Material(){
    shader = Shader();
    baseColor = {1, 1, 1};
    ambient = GlobalLight::color;
    diffuse = Texture2D();
    specular = Texture2D();
}

Material::Material(const std::string path){
    json j = FileLoader::loadJson(path);

    std::string vertexPath = j["vertexShader"].get<std::string>();
    std::string fragmentPath = j["fragmentShader"].get<std::string>();
    const char* cvertexPath = vertexPath.c_str();
    const char* cfragmentPath = fragmentPath.c_str();

    std::cout << "Mat pathes: " << cvertexPath << " " << cfragmentPath << '\n';

    shader = Shader(cvertexPath, cfragmentPath);
    baseColor = {j["baseColor"]["r"].get<float>(), j["baseColor"]["g"].get<float>(), j["baseColor"]["b"].get<float>()};
    ambient = GlobalLight::color;
    diffuse = Texture2D(j["diffuseTexture"].get<std::string>());
    specular = Texture2D(j["specularTexture"].get<std::string>());
    shininess = j["shininess"].get<float>();

    shader.setVec3("material.baseColor", baseColor);
    shader.setVec3("material.ambient", ambient);
    shader.setInt("material.diffuse", 0);
    diffuse.bind(0);
    shader.setInt("material.specular", 1);
    specular.bind(1);
    shader.setFloat("material.shininess", shininess);
}