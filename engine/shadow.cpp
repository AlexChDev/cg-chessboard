#include "engine.h"
#include <GL/freeglut.h>

Eng::Shadow::Shadow(Mesh* mesh) : Node("ShadowOf" + mesh->getName())
{
    meshToShadow = mesh;
}

Eng::Shadow::~Shadow() {}

bool Eng::Shadow::render(glm::mat4 matrix)
{
    Eng::Base& eng = Eng::Base::getInstance();

    // Assumi che l'oggetto all'ID 0 sia sempre la luce
    Eng::Light* light = dynamic_cast<Eng::Light*>(eng.getList()->getObject(1));
    if (!light) {
        std::cerr << "Errore: impossibile trovare una luce con ID 0." << std::endl;
        return false;
    }

    // Ottieni la posizione della luce
    glm::vec3 lightPosition = light->getWorldPosition();

    // Calcola il piano di proiezione
    float planeHeight = getDeepestPoint();

    // Prepara per il rendering
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE); // Permette il depth test senza scrivere nello z-buffer

    glLoadMatrixf(glm::value_ptr(matrix * meshToShadow->getFinalMatrix() * glm::scale(glm::mat4(1.0f), glm::vec3{ 1.1f, 0.01f, 1.1f })));
    glm::vec4 shadowColor = glm::vec4(0.0f, 0.0f, 0.0f, 0.9f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(shadowColor));
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(shadowColor));

    
    glBegin(GL_TRIANGLES);
    for (Vertex* v : meshToShadow->getVertices(0)) {
        glm::vec3 vertexPosition = v->getPosition();

        
        glm::vec3 lightDir = glm::normalize(vertexPosition - lightPosition);

        
        float t = (vertexPosition.y - planeHeight) / lightDir.y;
        glm::vec3 projectedPos =  vertexPosition - t * (lightDir);

        
        glNormal3fv(glm::value_ptr(v->getNormal()));
        glVertex3fv(glm::value_ptr(projectedPos));
    }
    glEnd();

   
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    return true;
}

float Eng::Shadow::getDeepestPoint()
{
    std::vector<Vertex*> vertices = meshToShadow->getVertices(0);
    float deepestPoint = vertices.at(0)->getPosition().y;
    for (Vertex* v : vertices) {
        if (v->getPosition().y < deepestPoint)
            deepestPoint = v->getPosition().y;
    }
    return deepestPoint;
}
