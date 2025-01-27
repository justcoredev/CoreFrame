#ifndef FILE_LOADER_HPP
#define FILE_LOADER_HPP

#include <string>
#include <iostream>
#include <fstream>
#include <filesystem>

#include <nlohmann/json.hpp>
using json = nlohmann::json;

class Image;

class FileLoader {
public:
    static std::string loadText(const std::string path);
    static Image loadImage(const std::string path);
    static json loadJson(const std::string path);
};

#endif // FILE_LOADER_HPP