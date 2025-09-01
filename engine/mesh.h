#pragma once 

/**
 * @class Mesh
 * @brief Represents a 3D mesh in a graphics environment.
 *
 * Inherits from Node. This class encapsulates a 3D mesh, which is a collection of vertices, and a material.
 * It provides functionalities to add vertices, render the mesh, and manage its material and shadow casting properties.
 */

 /////////////////
 // MESH CLASS //
 ///////////////

class ENG_API Mesh : public Eng::Node {

//////////
public: //
//////////
   /**
    * @brief Constructor for the Mesh class.
    *
    * @param name A std::string representing the name of the mesh..
    * @param material The material associated with the mesh.
    */
   Mesh(std::string name, Eng::Material material);

   /**
    * @brief Destructor for the Mesh class.
    * 
    * Cleans up resources used by the Mesh instance.
    */
   ~Mesh();

public:
   /**
    * @brief Add a vertex to the mesh at a specific Level of Detail (LOD).
    *
    * @param v A pointer to the Vertex object to be added.
    * @param lod An integer representing the level of detail at which this vertex is added.
    */
   void addVertex(Eng::Vertex* v, int lod);

   /**
    * @brief Get the vertices of the mesh at a specific Level of Detail (LOD).
    *
    * @param lod An integer representing the level of detail.
    *
    * @return A vector of pointers to Vertex objects.
    */
   std::vector<Eng::Vertex*> getVertices(int lod);

   /**
    * @brief Render function for the mesh.
    *
    * This function renders the mesh based on the given transformation matrix.
    *
    * @param cameraInv A glm::mat4 representing the inverse of the camera's matrix.
    * @return A boolean indicating the success of the rendering operation.
    */
   virtual bool render(glm::mat4 transform) override;

   /**
    * @brief Get the material associated with the mesh.
    * @return A pointer to the material.
    */
   Eng::Material* getMaterial();

   /**
    * @brief Get the color of the mesh based on a specific ID.
    *
    * @param id The ID to retrieve the color for.
    * @return The color corresponding to the provided ID.
    */
   glm::vec4 getColorBasedOnId(int id);
   /**
     * @brief Test method for the Mesh class.
     * @return An integer indicating the result of the test.
     */
   static int test();

/////////////
protected: //
/////////////
   /**
    * @brief Level of Detail (LOD) of the mesh.
    */
   int lod = 0;

///////////
private: //
///////////
   /**
    * @brief Material associated with the mesh.
    */
   Eng::Material material;

   /**
    * @brief Vector of vectors containing vertices for different Levels of Detail (LODs).
    */
   std::vector<std::vector<Eng::Vertex*>> vertices;
};