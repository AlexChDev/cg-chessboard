/**
 * @file		camera.cpp
 * @brief	Camera method 
 *
 *
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorniy (C) SUPSI [alex.chorniy@student.supsi.ch]
 */



 //////////////
 // #INCLUDE //
 //////////////

// Main include:

#include "engine.h"

// FreeGLUT:   
#include <GL/freeglut.h>


#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtx/euler_angles.hpp>


// Destructor
Eng::Camera::~Camera() {
}

glm::mat4 ENG_API Eng::Camera::getInverseCameraMat() {
    // Return the inverse of the camera's transformation matrix
    return glm::inverse(getTransform());
}

void Eng::Camera::setUserTransform(float x, float y, float z, float rx, float ry, float rz) {
    // Creazione della matrice di rotazione T-Pose (testa e camera)
    glm::mat4 rotate = glm::rotate(glm::mat4(1.0f), glm::radians(ry), glm::vec3(0.0f, 1.0f, 0.0f)); // Yaw (sinistra-destra)
    rotate = glm::rotate(rotate, glm::radians(rx), glm::vec3(1.0f, 0.0f, 0.0f)); // Pitch (su-giù)
    rotate = glm::rotate(rotate, glm::radians(rz), glm::vec3(0.0f, 0.0f, 1.0f)); // Roll (inclinazione laterale)

    // La traslazione viene applicata DOPO la rotazione
    glm::mat4 translate = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, z));

    // L'ordine corretto è ROTAZIONE PRIMA, poi TRASLAZIONE
    setTransform(translate * rotate);
}
