/**
 * @file    object.cpp
 * @brief   A simple graphical engine library
 * 
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorny (C) SUPSI [alex.chorny@student.supsi.ch]
 */

 //////////////
 // #INCLUDE //
 //////////////

#include "engine.h"

//////////////////////////
// BODY OF CLASS Object //
//////////////////////////

// Definition of static counter
unsigned int Eng::Object::idCounter = 1;

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of id attribute
 * @return value of the id attribute
 */
unsigned int Eng::Object::getId() {
	return id;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Setter of id attribute
 * @param newId new id to assign
 */
void Eng::Object::setId(unsigned int newId) {
	id = newId;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of name attribute
 * @return value of the name attribute
 */
std::string ENG_API Eng::Object::getName() {
	return name;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Setter of name attribute
 * @param newName new name to assign to name attribute
 */
void ENG_API Eng::Object::setName(std::string newName) {
	name = newName;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of nextId
 * @return value of the name attribute
 */

unsigned int ENG_API Eng::Object::getNextId() {
	idCounter++;
	return idCounter;
}