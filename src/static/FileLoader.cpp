#include "FileLoader.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image/stb_image.h>

#include "Image.hpp"

std::string FileLoader::loadText(const std::string cpath){
    std::string path = "res/" + cpath;
    //std::cout << "Current working directory: " << std::filesystem::current_path() << std::endl;
    std::cout << "Opening file: " << path << std::endl;
    std::ifstream file(path);
    if(!file.is_open()){
        std::cerr << "ERROR: Failed to open file: " << path << std::endl;
        return "";
    }

    std::string content;
    std::string line;
    while(std::getline(file, line)){
        content += line + "\n";
    }

    //std::cout << "Content loaded from the file:\n" << content << std::endl;

    return content;
}

Image FileLoader::loadImage(const std::string cpath){
    std::string path = "res/" + cpath;
    std::cout << "Opening file: " << path << std::endl;
    int width, height, channels;
    stbi_set_flip_vertically_on_load(true); 
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if(!data){
        std::cerr << "ERROR: Failed to load image: " << path << std::endl;
        return {nullptr, 0, 0, 0};
    }
    return {data, width, height, channels};
}

json FileLoader::loadJson(const std::string cpath){
    json j = json::parse(FileLoader::loadText(cpath));
    return j;
}