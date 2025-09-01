#pragma once

/**
    * @class Object
    * @brief Base class for objects in a 3D graphics environment.
    *
    * This class serves as a base for various objects in a 3D graphics context.
    * It provides fundamental attributes like ID and name, along with a basic render method.
    * It is designed to be extended by other specific classes that require these basic properties.
    * 
    * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
    * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
    * @author	Alex Chorny (C) SUPSI [alex.chorny@student.supsi.ch]
*/

///////////////////
// OBJECT CLASS //
/////////////////

class ENG_API Object {

//////////
public: //
//////////	
   /**
    * @brief Counter for generating unique IDs.
    */
   static unsigned int idCounter;

   /**
   * @brief Gets the ID of the object.
   *
   * @return An integer representing the ID of the object.
   */
   unsigned int getId();

   /**
    * @brief Set the ID of the object.
    * @param id The new ID for the object.
    */
   void setId(unsigned int id);

   /**
    * @brief Gets the name of the object.
    *
    * @return A std::string representing the name of the object.
    */
   std::string getName();

   /**
    * @brief Sets the name of the object.
    *
    * @param name A std::string representing the new name of the object.
    */
   void setName(std::string name);

   /**
    * @brief Render function for the object.
    *
    * This function is a pure virtual function that must be implemented by derived classes.
    *
    * @param transform The transformation matrix for rendering the object.
    * 
    * @return A boolean indicating the success of the rendering operation.
    */
   virtual bool render(glm::mat4 transform) = 0;

   /**
    * @brief Static method to get the next available ID for an object.
    *
    * @return An integer representing the next available ID.
    */
   unsigned int getNextId();

//////////
private: //
//////////	
   
   /**
    * @brief ID of the object.
    */
   unsigned int id = 0;

   /**
    * @brief Name of the object.
    */
   std::string name;
};