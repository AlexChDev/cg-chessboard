/**
 * @file		texture.cpp
 * @brief	Texture method
 *
 *
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorniy (C) SUPSI [alex.chorniy@student.supsi.ch]
 */



 //////////////
 // #INCLUDE //
 //////////////

#include "engine.h"

// FreeGLUT:   
#include <GL/freeglut.h>
#include <FreeImage.h>


//Constructor
Eng::Texture::Texture(const std::string& name) : width(0), height(0) {
    Object::setId(Object::getNextId());
    Object::setName(name);
}

//Destructor
Eng::Texture::~Texture() {}

bool ENG_API Eng::Texture::loadFromFile(const std::string& filePath) {

    std::cout << "Loading texture from file: " << filePath << std::endl;

    if (texId)
        glDeleteTextures(1, &texId);

    glGenTextures(1, &texId);
    glBindTexture(GL_TEXTURE_2D, texId);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    FIBITMAP* bitmap = FreeImage_Load(FreeImage_GetFileType(filePath.c_str(), 0), filePath.c_str());

    std::cout << "BPP: " << FreeImage_GetBPP(bitmap) << std::endl;

    // Flip texture
    FreeImage_FlipVertical(bitmap);

    if (FreeImage_GetBPP(bitmap) == 32) {
        // 32 bits -> RGBA colors
        gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA,
                            FreeImage_GetWidth(bitmap), 
                            FreeImage_GetHeight(bitmap),
                            GL_BGRA_EXT, GL_UNSIGNED_BYTE,
                            (void*)FreeImage_GetBits(bitmap));
    }
    else if (FreeImage_GetBPP(bitmap) == 24) {
        // 24 bits -> RGB colors
        gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB,
                            FreeImage_GetWidth(bitmap), 
                            FreeImage_GetHeight(bitmap),
                            GL_BGR_EXT, GL_UNSIGNED_BYTE,
                            (void*)FreeImage_GetBits(bitmap));
    }

    // Release bitmap
    FreeImage_Unload(bitmap);
    return true;
}

void ENG_API Eng::Texture::setTextureSettings(int width, int height) {
    this->width = width;
    this->height = height;
}

void ENG_API Eng::Texture::setTextureId(std::string filepath)
{
    loadFromFile(filepath);
}

bool ENG_API Eng::Texture::render(glm::mat4 matrix) {
    glBindTexture(GL_TEXTURE_2D, texId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 1);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    return true;
}

int Eng::Texture::getWidth() {
    return width;
}

int Eng::Texture::getHeight() {
    return width;
}

int ENG_API Eng::Texture::test() {

   Eng::Texture texture("TestTexture");

   // test setTextureSettings
   assert(texture.getWidth() == 0);
   assert(texture.getHeight() == 0);

   texture.setTextureSettings(100, 100);

   assert(texture.getWidth() == 100);
   assert(texture.getHeight() == 100);

   return 0;
}
