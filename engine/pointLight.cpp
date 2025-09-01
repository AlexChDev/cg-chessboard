/**
 * @file		pointLight.cpp
 * @brief	pointLight method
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

Eng::PointLight::PointLight(const std::string name, const int lightNumber, const glm::vec4 ambient,
	const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff) :
	Eng::Light{ name, lightNumber, ambient, diffuse, specular }, cutOff(cutOff) {};

bool Eng::PointLight::render(glm::mat4 matrix)
{
	glLightfv(getLightNumber(), GL_SPOT_CUTOFF, &cutOff);

	Eng::Light::render(matrix);

	return true;
}
