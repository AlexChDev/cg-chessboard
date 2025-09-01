#pragma once

/**
 * @class Light
 * @brief Represents a light source in a 3D scene.
 *
 * Inherits from the Node class. This class encapsulates properties and behaviors of a light source,
 * including ambient, diffuse, and specular lighting components, as well as attenuation factors. It also
 * supports setting and getting the light's position in the scene.
 */

 //////////////////
 // LIGHT CLASS //
 ////////////////

class ENG_API Light : public Eng::Node {

//////////
public: //
//////////
   /**
    * @brief Constructor for Light class.
    *
    * Initializes a new instance of the Light class with specified properties.
    *
    * @param name A std::string representing the name of the light.
    * @param lightNumber An integer representing the light number in the scene.
    * @param ambient A glm::vec4 representing the ambient color of the light.
    * @param diffuse A glm::vec4 representing the diffuse color of the light.
    * @param specular A glm::vec4 representing the specular color of the light.
    */
   Light(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular);

   /**
    * @brief Destructor for the Light class.
    * 
    * Cleans up resources used by the Light instance.
    */
   ~Light();
 
public: 

   /**
    * @brief Get the light number associated with the light.
    * 
    * @return The light number.
    */
   int getLightNumber();

   /**
    * @brief Set the position of the light.
    */
   void setPosition();

   /**
    * @brief Set the position of the light.
    * 
    * @param pos The new position of the light.
    */
   void setPosition(glm::vec4 pos);

   /**
    * @brief Get the position of the light.
    * 
    * @return The position of the light.
    */
   glm::vec4 getPosition();

   /**
    * @brief Get the constant attenuation coefficient of the light.
    * 
    * @return The constant attenuation coefficient.
    */
   float getConstantAttenuation();

   /**
    * @brief Get the linear attenuation coefficient of the light.
    * 
    * @return The linear attenuation coefficient.
    */
   float getLinearAttenuation();

   /**
    * @brief Get the quadratic attenuation coefficient of the light.
    * 
    * @return The quadratic attenuation coefficient.
    */
   float getQuadraticAttenuation();

   /**
    * @brief Set the constant attenuation coefficient of the light.
    * 
    * @param constantAttenuation The new constant attenuation coefficient.
    */
   void setConstantAttenuation(float constantAttenuation);

   /**
    * @brief Set the linear attenuation coefficient of the light.
    * 
    * @param linearAttenuation The new linear attenuation coefficient.
    */
   void setLinearAttenuation(float linearAttenuation);

   /**
    * @brief Set the quadratic attenuation coefficient of the light.
    * 
    * @param quadraticAttenuation The new quadratic attenuation coefficient.
    */
   void setQuadraticAttenuation(float quadraticAttenuation);

   /**
    * @brief Set the intensity of the light.
    * 
    * @param intensity The new intensity of the light.
    */
   void setIntensity(float intensity);

   /**
    * @brief Get the next available light number.
    * 
    * @return The next available light number.
    */
   static int getNextLightNumber();

   /**
    * @brief Render function for the light.
    *
    * This function renders the light based on the given transformation matrix.
    *
    * @param transform The transformation matrix for rendering the light.
    * 
    * @return A boolean indicating the success of the rendering operation.
    */
   virtual bool render(glm::mat4 transform) override;

   /**
    * @brief Set the transformation matrix for the light.
    *
    * @param transform The new transformation matrix for the light.
    */
   virtual void setTransform(glm::mat4 transform) override;

   /**
   * @brief Perform a test operation for the Light class.
   * @return An integer indicating the result of the test.
   */
   static int test();

///////////
private: //
///////////
   static int nextNumber;  ///< Static variable to track the next available light number.
   int lightNumber;        ///< The light number associated with the light.
   glm::vec4 ambient;      ///< The ambient color of the light.
   glm::vec4 diffuse;      ///< The diffuse color of the light.
   glm::vec4 specular;     ///< The specular color of the light.
   glm::vec4 position{ 0.0f, 0.0f, 0.0f, 1.0f };  ///< The position of the light.

   float constantAttenuation = 1.0f;   ///< The constant attenuation coefficient of the light.
   float linearAttenuation = 0.0f;     ///< The linear attenuation coefficient of the light.
   float quadraticAttenuation = 0.0f;  ///< The quadratic attenuation coefficient of the light.
   float intensity = 10.0f;             ///< The intensity of the light.
};  