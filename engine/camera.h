#pragma once
/**
 * @class Camera
 * @brief Represents a camera in a 3D environment.
 *
 * This class inherits from Node and is responsible for handling camera-related operations.
 */

 ///////////////////
 // CAMERA CLASS //
 /////////////////

class ENG_API Camera : public Eng::Node {

//////////
public: //
//////////

      /**
       * @brief Constructor for the Camera class.
       * @param name The name of the camera.
       */
   Camera(std::string name) : Node(name) {};

   /**
    * @brief Destructor for the Camera class.
    */
   ~Camera();

   /**
    * @brief Get the inverse transformation matrix of the camera.
    * @return The inverse camera matrix.
    */
   glm::mat4 getInverseCameraMat();

   /**
    * @brief Set user-defined transformation for the camera.
    * @param x Translation along the x-axis.
    * @param y Translation along the y-axis.
    * @param z Translation along the z-axis.
    * @param rx Rotation around the x-axis (in degrees).
    * @param ry Rotation around the y-axis (in degrees).
    * @param rz Rotation around the z-axis (in degrees).
    */
   void setUserTransform(float x, float y, float z, float rx, float ry, float rz);
};