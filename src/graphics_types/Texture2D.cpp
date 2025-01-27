#include "Texture2D.hpp"

#include "GL.hpp"
#include "FileLoader.hpp"
#include "Image.hpp"

Texture2D::Texture2D(std::string path){
    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    Image image = FileLoader::loadImage(path);
    width = image.width;
    height = image.height;
    channels = image.channels;

    GLenum format;
    if(channels == 1) format = GL_RED;
    else if(channels == 3) format = GL_RGB;
    else if(channels == 4) format = GL_RGBA;

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, format, GL_UNSIGNED_BYTE, image.data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, 0);
}

Texture2D::Texture2D(){
    ID = 0;
    width = height = channels = 0;
}

void Texture2D::bind(int activeTextureID){
    glActiveTexture(GL_TEXTURE0 + activeTextureID);
    glBindTexture(GL_TEXTURE_2D, ID);
}

void Texture2D::bind(){
    bind(0);
}