#pragma once 

/**
 * @class Node
 * @brief Represents a node in a scene graph for a 3D graphics environment.
 *
 * Inherits from Object. This class is a fundamental part of the scene graph, representing a node that can
 * have child nodes and a parent node. It handles operations such as rendering, hierarchy management,
 * transformation, and spatial queries.
 * 
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorny (C) SUPSI [alex.chorny@student.supsi.ch]
 */

 /////////////////
 // NODE CLASS //
 ///////////////

class ENG_API Node : public Eng::Object {

//////////
public: //
/////////
   /**
    *@brief Constructor for the Node class.
    * @param name The name of the node.
    */
   Node(std::string name);

   /**
    * @brief Destructor for the Node class.
    */
   ~Node();

   /**
    * @brief Get the transformation matrix of the node.
    *
    * @return A glm::mat4 representing the local transformation.
    */
   glm::mat4 getTransform() const;

   /**
    * @brief Sets the local transformation matrix of this node.
    *
    * @param transform A glm::mat4 representing the new local transformation.
    */
   virtual void setTransform(glm::mat4 transform);

   /**
    * @brief Get the final transformation matrix of the node.
    *
    * @return A glm::mat4 representing the final transformation matrix.
    */
   glm::mat4 getFinalMatrix() const;

   /**
    * @brief Get the child node at a specific index.
    *
    * @param n The index of the child node to retrieve.
    *
    * @return A pointer to the N-th child Node, nullptr if the index is out of range..
    */
   Node* getChildAt(int index);

   /**
    * @brief Get the world position of the node.
    *
    * @return A glm::vec3 representing the world position.
    */
   glm::vec3 getWorldPosition() const;

   /**
    * @brief Set the world position of the node.
    *
    * @param position A glm::vec3 representing the new world position.
    */
   virtual void setWorldPosition(glm::vec3 position);

   /**
    * @brief Add a child node to the node.
    *
    * @param child A pointer to the Node to add as a child.
    *
    * @return A boolean indicating the success of adding the child.
    */
   bool addChild(Node* child);

   /**
    * @brief Remove a child node from the node.
    *
    * @param child The child node to remove.
    *
    * @return A boolean indicating the success of removing the child.
    */
   bool removeChild(Node* child);

   /**
    * @brief Get the vector of child nodes.
    *
    * @return The vector of child nodes.
    */
   std::vector<Node*> getChildren();

   /**
    * @brief Set the vector of child nodes.
    *
    * @param children The new vector of child nodes.
    */
   void setChildren(std::vector<Node*> children);

   /**
    * @brief Get the number of child nodes.
    *
    * @return The number of child nodes.
    */
   unsigned int getNumberOfChildren();

   /**
    * @brief Get the parent node.
    *
    * @return The parent node.
    */
   Node* getParent();

   /**
    * @brief Set the parent node.
    *
    * @param parent The new parent node.
    */
   void setParent(Node* parent);

   /**
     * @brief Set the scale factor of the node.
     * @param scale The new scale factor.
     */
   void setScale(float scale);

   /**
    * @brief Get the scale factor of the node.
    * @return The scale factor.
    */
   float getScale() const;

   /**
    * @brief Render function for the object.
    *
    * @param transform The transformation matrix for rendering the object.
    *
    * @return A boolean indicating the success of the rendering operation.
    */
   virtual bool render(glm::mat4 transform) override;

   /**
       * @brief Test method for the Node class.
       * @return An integer indicating the result of the test.
       */
   static int test();

///////////
private: //
//////////	 
   std::vector<Node*> children;             ///< The vector of pointers to child nodes.
   glm::mat4 transform = glm::mat4(1.0f);   ///< The transformation matrix of the node.
   Node* parent;                            ///< The pointer to the parent node.
   float scale;                             ///< The scale factor of the node.

};