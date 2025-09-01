/**
 * @file		list.cpp
 * @brief	List method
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

void ENG_API Eng::List::addEntry(Eng::Node* root)
{
    Eng::Node* node = root->getChildAt(0);
    int children = root->getNumberOfChildren();
    for (int i = 1; i <= children; i++) {
        Eng::Light* v;
        if ((v = dynamic_cast<Eng::Light*>(node))) {
            if (v->getLightNumber() <= GL_LIGHT7)
                objectsList.push_front(node);
        }
        else {
            objectsList.push_back(node);
        }
        if (node != NULL && node->getNumberOfChildren() > 0) {
            addEntry(node);
        }
        node = root->getChildAt(i);
    }
}

void ENG_API Eng::List::popEntry()
{
    objectsList.pop_back();
}

bool Eng::List::render(glm::mat4 cameraMatrix)
{
    std::list<Node*>::iterator it;

    //Render each list element
    for (it = objectsList.begin(); it != objectsList.end(); it++)
    {
        if (DirectionalLight* v = dynamic_cast<DirectionalLight*>(*it))
            v->render(cameraMatrix);
        if (PointLight* v = dynamic_cast<PointLight*>(*it))
            v->render(cameraMatrix);
        if (SpotLight* v = dynamic_cast<SpotLight*>(*it))
            v->render(cameraMatrix);
        else
            (*it)->render(cameraMatrix);
    }
    return true;
}

Eng::Node ENG_API* Eng::List::getObject(int index)
{
    std::list<Eng::Node*>::iterator it;
    int counter = 0;
    for (it = objectsList.begin(); it != objectsList.end(); it++) {
        if (counter == index)
            return (*it);
        counter++;
    }
    return NULL;
}

int ENG_API Eng::List::size()
{
    return objectsList.size();
}

Eng::Node ENG_API* Eng::List::getObjectById(int id) {
    std::list<Eng::Node*>::iterator it;
    for (it = objectsList.begin(); it != objectsList.end(); it++)
    {
        if ((*it)->getId() == id)
            return (*it);
    }
    return NULL;
}

void ENG_API Eng::List::removeById(int id) {
   objectsList.remove(getObjectById(id));
}

void ENG_API Eng::List::addNode(Eng::Node* node) {
   objectsList.push_back(node);
}