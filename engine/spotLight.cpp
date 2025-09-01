/**
 * @file		spotLight.cpp
 * @brief	spotLight method
 *
 *
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorniy (C) SUPSI [alex.chorniy@student.supsi.ch]
 */



 //////////////
 // #INCLUDE //
 //////////////

#include "engine.h"

#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>

Eng::SpotLight::SpotLight(const std::string name, const int lightNumber, const glm::vec4 ambient,
	const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff, const glm::vec3 direction) :
	Eng::PointLight{ name, lightNumber, ambient, diffuse, specular, cutOff }, direction(direction) {};

bool Eng::SpotLight::render(glm::mat4 matrix)
{
	glLightfv(getLightNumber(), GL_SPOT_DIRECTION, glm::value_ptr(glm::vec4(direction, 1.0f)));
	Eng::PointLight::render(matrix);

	return true;
}
