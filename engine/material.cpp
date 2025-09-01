/**
 * @file		materia.cpp
 * @brief	Material method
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


// Constructor
Eng::Material::Material()
{
	Object::setId(Object::getNextId());
	Object::setName("default");
	this->setEmission(glm::vec4(0.0));
	this->setAmbient(glm::vec4(0.0));
	this->setDiffuse(glm::vec4(0.0));
	this->setSpecular(glm::vec4(0.0));
	this->setShininess(0.0);
}

// Constructor
Eng::Material::Material(const std::string name, glm::vec4 _emission, glm::vec4 _ambient, glm::vec4 _diffuse, glm::vec4 _specular, float _shininess)
{
	Object::setId(Object::getNextId());
	Object::setName(name);
	this->setEmission(_emission);
	this->setAmbient(_ambient);
	this->setDiffuse(_diffuse);
	this->setSpecular(_specular);
	this->setShininess(_shininess);
}

// Destructor
Eng::Material::~Material() {}

// Setters -----------------------------------------------------

void ENG_API Eng::Material::setShininess(float shininess)
{
	this->shininess = shininess;
}

void ENG_API Eng::Material::setEmission(glm::vec4 emission)
{
	this->emission = emission;
}

void ENG_API Eng::Material::setAmbient(glm::vec4 ambient)
{
	this->ambient = ambient;
}

void ENG_API Eng::Material::setDiffuse(glm::vec4 diffuse)
{
	this->diffuse = diffuse;
}

void ENG_API Eng::Material::setSpecular(glm::vec4 specular)
{
	this->specular = specular;
}

void ENG_API Eng::Material::setTexture(Eng::Texture* texture)
{
	this->texture = texture;
}

// Getters -----------------------------------------------------

glm::vec4 ENG_API Eng::Material::getEmission()
{
	return emission;
}

glm::vec4 ENG_API Eng::Material::getAmbient()
{
	return ambient;
}

glm::vec4 ENG_API Eng::Material::getDiffuse()
{
	return diffuse;
}

glm::vec4 ENG_API Eng::Material::getSpecular()
{
	return specular;
}

float ENG_API Eng::Material::getShininess()
{
	return shininess;
}

Eng::Texture* Eng::Material::getTexture()
{
	return texture;
}

bool ENG_API Eng::Material::render(glm::mat4 matrix)
{
	if (texture != nullptr)
		texture->render(matrix);

	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(ambient));
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(emission));
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(diffuse));
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(specular));

	return true;
}

int ENG_API Eng::Material::test() {

	Eng::Material material("TestMaterial", glm::vec4(0.0f, 0.0f, 0.0f, 1.0f), glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), glm::vec4(0.0f, 1.0f, 0.0f, 1.0f), glm::vec4(0.0f, 0.0f, 1.0f, 1.0f), 1.0);

	// test setEmission
	assert(material.getEmission() == glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
	material.setEmission(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	assert(material.getEmission() == glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));

	// test setAmbient
	assert(material.getAmbient() == glm::vec4(1.0, 0.0f, 0.0f, 1.0f));
	material.setAmbient(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
	assert(material.getAmbient() == glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));

	// test setDiffuse
	assert(material.getDiffuse() == glm::vec4(0.0f, 1.0f, 0.0f, 1.0f));
	material.setDiffuse(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
	assert(material.getDiffuse() == glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));

	// test setSpecular
	assert(material.getSpecular() == glm::vec4(0.0f, 0.0f, 1.0f, 1.0f));
	material.setSpecular(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
	assert(material.getSpecular() == glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));

	// test setShininess
	assert(material.getShininess() == 1.0f);
	material.setShininess(0.2f);
	assert(material.getShininess() == 0.2f);

	return 0;
}