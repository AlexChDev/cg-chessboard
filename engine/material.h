#pragma once

/**
 * @class Material
 * @brief Represents a material in a 3D graphics environment.
 *
 * Inherits from the Object class. This class encapsulates material properties such as emission, ambient,
 * diffuse, specular components, and shininess, which are used to determine how the material interacts with light.
 * It also supports texture mapping.
 */

 /////////////////////
 // MATERIAL CLASS //
 ///////////////////

class ENG_API Material : public Eng::Object {

//////////
public: //
//////////

   // Constructor
   /**
    * @brief Default constructor for the Material class
    */
   Material();

   /**
    * @brief Constructor for the Material class with specified properties.
    * 
    * @param name A std::string representing the name of the material.
    * @param _emission A glm::vec4 representing emission color of the material.
    * @param _ambient A glm::vec4 representing the ambient color of the material.
    * @param _diffuse A glm::vec4 representing the diffuse color of the material.
    * @param _specular A glm::vec4 representing the specular color of the material.
    * @param _shininess A float representing the shininess of the material.
    */
   Material(const std::string name, glm::vec4 _emission, glm::vec4 _ambient, glm::vec4 _diffuse, glm::vec4 _specular, float _shininess);

   /**
    * @brief Destructor for the Material class.
    * 
    * Cleans up resources used by the Material instance.
    */
   ~Material();

   /**
    * @brief Set the shininess coefficient of the material.
    *
    * @param shininess A float representing the shininess to be set.
    */
   void setShininess(float shininess);

   /**
    * @brief Set the emission color of the material.
    *
    * @param emission A glm::vec4 representing the emission color to be set.
    */
   void setEmission(glm::vec4 emission);

   /**
    * @brief Set the ambient color of the material.
    *
    * @param ambient The new ambient color.
    */
   void setAmbient(glm::vec4 ambient);

   /**
    * @brief Set the diffuse color of the material.
    *
    * @param diffuse The new diffuse color.
    */
   void setDiffuse(glm::vec4 diffuse);

   /**
    * @brief Set the specular color of the material.
    *
    * @param specular The new specular color.
    */
   void setSpecular(glm::vec4 specular);

   /**
    * @brief Set the texture associated with the material.
    *
    * @param texture A pointer to the Texture object to be associated with this material.
    */
   void setTexture(Eng::Texture* texture);

   /**
    * @brief Get the emission color of the material.
    *
    * @return The emission color.
    */
   glm::vec4 getEmission();

   /**
    * @brief Get the ambient color of the material.
    *
    * @return The ambient color.
    */
   glm::vec4 getAmbient();

   /**
    * @brief Get the diffuse color of the material.
    *
    * @return The diffuse color.
    */
   glm::vec4 getDiffuse();

   /**
    * @brief Get the specular color of the material.
    *
    * @return The specular color.
    */
   glm::vec4 getSpecular();

   /**
    * @brief Get the shininess coefficient of the material.
    *
    * @return The shininess coefficient.
    */
   float getShininess();

   /**
    * @brief Get the texture associated with the material.
    *
    * @return The texture.
    */
   Eng::Texture* getTexture();

   /**
    * @brief Render function for the material.
    *
    * @param trasform A glm::mat4 representing the trasformation matrix for rendering the material.
    *
    * @return A boolean indicating the success of the rendering operation.
    */
   virtual bool render(glm::mat4 transform) override;
   /**
     * @brief Perform a test operation for the Light class.
     * @return An integer indicating the result of the test.
     */
   static int test();
///////////
private: //
///////////

   // Material settings
   glm::vec4 emission;     ///< The emission color of the material.
   glm::vec4 ambient;      ///< The ambient color of the material.
   glm::vec4 diffuse;      ///< The diffuse color of the material.
   glm::vec4 specular;     ///< The specular color of the material.
   float shininess;        ///< The shininess coefficient of the material.
   Eng::Texture* texture;       ///< The texture associated with the material.
};