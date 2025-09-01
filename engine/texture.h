/**
 * @class   Texture
 * @brief   Texture class definition
 *
 * This file contains the declaration of the Texture class, which is a derived class from the Object class.
 * It represents a texture with functionalities to load from a file, set texture settings, and render.
 * 
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorniy (C) SUPSI [alex.chorniy@student.supsi.ch]
 */

#pragma once

// OpenGL constants for texture anisotropy
#define GL_TEXTURE_MAX_ANISOTROPY_EXT        0x84FE
#define GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT    0x84FF

////////////////////
// TEXTURE CLASS //
//////////////////

/**
 * @brief Texture class, extends Object.
 */
class ENG_API Texture : public Eng::Object {

//////////
public: //
//////////

   /**
    * @brief Constructor for Texture.
    *
    * @param name The name of the texture.
    */
   Texture(const std::string& name);

   /**
    * @brief Destructor for Texture.
    */
   ~Texture();

   /**
    * @brief Load texture from a file.
    *
    * @param filePath The file path of the texture.
    * @return A boolean indicating the success of loading the texture.
    */
   bool loadFromFile(const std::string& filePath);

   /**
    * @brief Set texture settings (hypothetical example).
    *
    * @param width The width of the texture.
    * @param height The height of the texture.
    */
   void setTextureSettings(int width, int height);

   /**
    * @brief Set texture ID.
    *
    * @param textureId The texture ID.
    */
   void setTextureId(std::string textureId);

   /**
    * @brief Render function for the texture.
    *
    * @param transform The transformation matrix for rendering the object.
    * 
    * @return A boolean indicating the success of the rendering operation.
    */
   virtual bool render(glm::mat4 transform) override;

   /**
    * @brief Get the width of the texture.
    *
    * @return The width of the texture.
    */
   int getWidth();

   /**
    * @brief Get the height of the texture.
    *
    * @return The height of the texture.
    */
   int getHeight();
   /**
     * @brief Test method for the texture.
     *
     * @return An integer indicating the result of the test.
     */
   static int test();

///////////
private: //
///////////

   /**
    * @brief File path of the texture.
    */
   std::string filePath;

   /**
    * @brief Width of the texture.
    */
   int width;

   /**
    * @brief Height of the texture.
    */
   int height;

   /**
    * @brief Texture ID.
    */
   unsigned int texId = 0;

   /**
    * @brief Bitmap data for the texture.
    */
   unsigned char* bitmap = new unsigned char[256 * 256 * 3];

};