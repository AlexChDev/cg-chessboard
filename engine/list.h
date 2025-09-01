#pragma once 

/**
 * @class List
 * @brief Manages a collection of Node objects for rendering and interaction.
 *
 * Inherits from the Object class. This class is designed to handle a list of Node objects,
 * providing functionalities to add, render, and manage these nodes in a 3D graphics environment.
 */

 /////////////////
 // LIST CLASS //
 ///////////////

class ENG_API List : public Eng::Object {
public:
   /**
    * @brief Constructor for the List class.
    *
    * Initializes a new instance of the List class. The constructor is empty as the initialization
    * of the list is handled automatically.
    */
   List() {}

   /**
    * @brief Adds a Node to the list.
    *
    * @param node A pointer to the Node object to be added to the list.
    */
   void addEntry(Eng::Node* node);
   
   /**
    * @brief Pop the last Node in the list.
    */
   void popEntry();

   /**
    * @brief Renders all Node objects in the list.
    *
    * @param transform A glm::mat4 representing the camera matrix used for rendering.
    * 
    * @return A boolean indicating the success of the rendering operation.
    */
   bool render(glm::mat4 transform) override;

   /**
    * @brief Retrieves a Node object from the list by its index.
    *
    * @param index The index of the Node object in the list.
    * @return A pointer to the requested Node object, or nullptr if the index is out of range.
    */
   Eng::Node* getObject(int index);

   /**
     * @brief Get a Node from the list based on its ID.
     * @param id The ID of the Node to retrieve.
     * @return The Node with the specified ID.
     */
   Eng::Node* getObjectById(int id);

   /**
    * @brief Gets the number of Node objects in the list.
    *
    * @return An integer representing the number of Node objects in the list.
    */
   int size();

   /**
    * @brief Remove the Node with the ID equal to id.
    */
   void removeById(int id);

   /**
    * @brief adds a Node to the end of the list.
    * @param node A pointer to the Node object to be added to the list
    */
   void addNode(Eng::Node* node);

private:
   std::list<Eng::Node*> objectsList; ///< A list of pointers to Node objects.
};
