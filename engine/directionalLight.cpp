/**
 * @file		directionalLight.cpp
 * @brief	Directional Light method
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

Eng::DirectionalLight::DirectionalLight(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular) :
	Light{ name, lightNumber, ambient, diffuse, specular } {

}

bool Eng::DirectionalLight::render(glm::mat4 matrix) {
	Light::render(matrix);
	return true;
}

void Eng::DirectionalLight::setTransform(glm::mat4 transform) {
	Light::setTransform(transform);
}
