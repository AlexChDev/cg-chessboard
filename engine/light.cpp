/**
 * @file		light.cpp
 * @brief	Light method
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

#include <glm/gtc/type_ptr.hpp>

// Initialize the static variable
int Eng::Light::nextNumber = 0;

ENG_API Eng::Light::Light(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular)
    : Eng::Node(name), lightNumber(lightNumber), ambient(ambient), diffuse(diffuse), specular(specular) {
    // Enable lighting and the specific light
    glEnable(GL_LIGHTING);
    glEnable(lightNumber);
    glLightModelf(GL_LIGHT_MODEL_LOCAL_VIEWER, 1.0f);
}

Eng::Light::~Light() {
    nextNumber--;
}

void Eng::Light::setPosition() {
    // Calculate position based on the final transformation matrix
    glm::mat4 finalMatrix = getFinalMatrix();
    glm::vec4 finalPosition = finalMatrix[3];
    position = finalPosition;
}

void Eng::Light::setPosition(glm::vec4 pos) {
    position = pos;
}

glm::vec4 ENG_API Eng::Light::getPosition() {
    return position;
}

void ENG_API Eng::Light::setTransform(glm::mat4 transform) {
    Eng::Node::setTransform(transform);
    setPosition();
}

int ENG_API Eng::Light::getNextLightNumber() {
    return GL_LIGHT0 + nextNumber++;
}

int Eng::Light::getLightNumber() {
    return lightNumber;
}

float ENG_API Eng::Light::getConstantAttenuation() {
    return constantAttenuation;
}

float ENG_API Eng::Light::getLinearAttenuation() {
    return linearAttenuation;
}

float ENG_API Eng::Light::getQuadraticAttenuation() {
    return quadraticAttenuation;
}

void ENG_API Eng::Light::setConstantAttenuation(float constantAttenuation) {
    this->constantAttenuation = constantAttenuation;
}

void ENG_API Eng::Light::setLinearAttenuation(float linearAttenuation) {
    this->linearAttenuation = linearAttenuation;
}

void ENG_API Eng::Light::setQuadraticAttenuation(float quadraticAttenuation) {
    this->quadraticAttenuation = quadraticAttenuation;
}

void ENG_API Eng::Light::setIntensity(float intensity) {
    this->intensity = intensity;
}

bool ENG_API Eng::Light::render(glm::mat4 matrix) {

    // Applica la matrice di trasformazione della luce
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));

    // Configura i parametri della luce
    glLightfv(lightNumber, GL_AMBIENT, glm::value_ptr(ambient));
    glLightfv(lightNumber, GL_DIFFUSE, glm::value_ptr(diffuse * intensity));
    glLightfv(lightNumber, GL_SPECULAR, glm::value_ptr(specular));

    // Attenuazione della luce
    glLightfv(lightNumber, GL_CONSTANT_ATTENUATION, &constantAttenuation);
    glLightfv(lightNumber, GL_LINEAR_ATTENUATION, &linearAttenuation);
    glLightfv(lightNumber, GL_QUADRATIC_ATTENUATION, &quadraticAttenuation);

    // Posizionamento della luce
    glLightfv(lightNumber, GL_POSITION, glm::value_ptr(glm::vec4(0.0f, 0.0f, 0.0f, position.w)));

    // Evita di disabilitare le texture globalmente
    glPushAttrib(GL_ENABLE_BIT);  // Salva lo stato attuale di GL
    glDisable(GL_TEXTURE_2D);     // Solo per la sfera della luce

    // Renderizza la sfera della luce solo per visualizzazione
    glMaterialfv(GL_FRONT, GL_EMISSION, glm::value_ptr(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f)));
    glutSolidSphere(0.5, 16, 16);  // Sfera con più dettagli

    glPopAttrib();  // Ripristina GL_TEXTURE_2D

    return true;
}


int ENG_API Eng::Light::test() {
   return 0;
}