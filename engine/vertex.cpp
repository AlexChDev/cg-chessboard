/**
 * @file    vertex.cpp
 * @brief   A simple vertex class
 *
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorny (C) SUPSI [alex.chorny@student.supsi.ch]
 */


 //////////////
 // #INCLUDE //
 //////////////

#include "engine.h"

////////////////////////
// BODY OF CLASS Node //
////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Constructor of vertex class
 * @param position and normal of the vertex object
 */
Eng::Vertex::Vertex(glm::vec3 position, glm::vec3 normal) :
	position(position), normal(normal), textureCoordinates(glm::vec2(0.0f)) {}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Destructor of node class
 */
Eng::Vertex::~Vertex() {}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of vertex position 
 * @return vec3 position
 */
glm::vec3 Eng::Vertex::getPosition() {
	return position;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of vertex normal
 * @return vec3 normal
 */
glm::vec3 Eng::Vertex::getNormal() {
	return normal;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of texture coordinates
 * @return vec2 texture coordinates
 */
glm::vec2 Eng::Vertex::getTextureCoordinates() {
	return textureCoordinates;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Setter of texture coordinates
 * @return vec2 texture coordinates 
 */
void Eng::Vertex::setTextureCoordinates(glm::vec2 textCoord) {
	textureCoordinates = textCoord;
}