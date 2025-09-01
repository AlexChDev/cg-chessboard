/**
 * @file    node.cpp
 * @brief   A simple node class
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

////////////////////////
// BODY OF CLASS Node //
////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Constructor of node class
 * @param name name of the node object
 */
Eng::Node::Node(std::string name) {
	Object::setId(Object::getNextId());
	Object::setName(name);
	this->setParent(nullptr);
	scale = 1.0f;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Destructor of node class
 */
Eng::Node::~Node() {}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Adds a given node to the children vector
 * @param nodeToAdd Node to add
 * @return true if operation has been completed without any errors.
 */
bool ENG_API Eng::Node::addChild(Node* nodeToAdd) {
	nodeToAdd->setParent(this);
	children.push_back(nodeToAdd);
	return true;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Removes a given node from the children vector
 * @param nodeToRemove Node to remove
 * @return true if operation has been completed without any errors (also if node has not been found).
 */
bool ENG_API Eng::Node::removeChild(Node* nodeToRemove) {
	auto child = std::find(children.begin(), children.end(), nodeToRemove);
	if (child != children.end()) {
		// Delete the node before erasing it from the vector
		// delete *child;

		// Erase the node from the vector
		children.erase(child);
		return true;
	}
	return false;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of the children vector
 * @return children vector
 */
std::vector<Eng::Node*> ENG_API Eng::Node::getChildren() {
	return children;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Setter of the children structure
 * @param newChildren New children vector
 */
void ENG_API Eng::Node::setChildren(std::vector<Eng::Node*> newChildren) {
	children = newChildren;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of the parent node
 * @return Parent node
 */
Eng::Node* Eng::Node::getParent() {
	return parent;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Setter of the parent node
 * @param newParent New parent node
 */
void ENG_API Eng::Node::setParent(Eng::Node* newParent) {
	parent = newParent;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Render method that renders a given object through its matrix
 * @param mat matrix
 * @param attr additional attributes
 * @return false value
 */
bool ENG_API Eng::Node::render(glm::mat4 mat) {
	return false;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Scale setter method
 * @param float scale
 */
void ENG_API Eng::Node::setScale(float scale)
{
	this->scale = scale;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Scale getter method
 * @param float scale
 * @return float scale
 */
float Eng::Node::getScale() const
{
	return scale;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of the transform matrix
 * @return transform matrix
 */
glm::mat4 ENG_API Eng::Node::getTransform() const
{
	return transform;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Setter of the transform matrix
 * @param transform New transform matrix
 */
void ENG_API Eng::Node::setTransform(glm::mat4 transform)
{
	Node::transform = transform;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of the final matrix, which is the matrix of the node multiplied by the matrices of its parents
 * @return final matrix
 */
glm::mat4 ENG_API Eng::Node::getFinalMatrix() const {

	Node* par = parent;
	std::vector<Node*> parents;
	while (par != nullptr) {
		parents.push_back(par);
		par = par->getParent();
	}

	glm::mat4 m = glm::mat4(1.0f);
	for (int i = parents.size() - 1; i >= 0; i--) {
		par = parents.at(i);
		m *= par->getTransform();
	}
	m *= transform;

	return m;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of the world position of the node
 * @return world position
 */
glm::vec3 ENG_API Eng::Node::getWorldPosition() const {
	return glm::vec3(getFinalMatrix()[3]);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Setter of the world position of the node
 * @param position New world position
 */
void ENG_API Eng::Node::setWorldPosition(glm::vec3 position) {
	transform[3] = glm::vec4(position, 1.0f);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of the number of children
 * @return Number of children
 */
unsigned int ENG_API Eng::Node::getNumberOfChildren() {
	return children.size();
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Getter of the Children at index position
 * @return a index-Node children
 */

Eng::Node* Eng::Node::getChildAt(int index) {
	if (children.empty() || index >= (int)children.size())
		return nullptr;

	return children.at(index);
}

int ENG_API Eng::Node::test() {

	Eng::Node node("TestNode");
	Eng::Node child1Node("Child1Node");
	Eng::Node child2Node("Child2Node");

	// test addChild
	assert(node.getChildren().size() == 0);

	node.addChild(&child1Node);
	node.addChild(&child2Node);

	assert(node.getChildren().size() == 2);

	// test removeChild
	assert(node.getChildren().size() == 2);
	node.removeChild(&child2Node);
	assert(node.getChildren().size() == 1);

	// test getParent
	assert(child1Node.getParent() == &node);
	child1Node.setParent(&child2Node);
	assert(child1Node.getParent() == &child2Node);

	return 0;
}

