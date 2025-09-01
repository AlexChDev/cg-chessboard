/**
 * @file		mesh.cpp
 * @brief	Mesh method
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


#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>
#include <glm/ext/matrix_transform.hpp>

// Constructor
Eng::Mesh::Mesh(std::string name, Material material)
    : Node(name), material(material) {
    vertices.resize(1); // Start with a single LOD level (LOD 0)
}

// Destructor
Eng::Mesh::~Mesh() {
    // Cleanup: Delete all vertices across all LOD levels
    for (auto& lodVertices : vertices) {
        for (auto vertex : lodVertices) {
            delete vertex;
        }
    }
}

void Eng::Mesh::addVertex(Eng::Vertex* v, int lod) {
    // Ensure the vertices vector can accommodate the given LOD level
    if (vertices.size() <= lod) {
        vertices.resize(lod + 1);
    }
    vertices[lod].push_back(v);
}

std::vector<Eng::Vertex*> Eng::Mesh::getVertices(int lod) {
    if (lod >= 0 && lod < vertices.size()) {
        return vertices[lod];
    }
    return {}; // Return an empty vector if the LOD level is invalid
}

bool ENG_API Eng::Mesh::render(glm::mat4 matrix) {
    material.render(matrix); // Apply material properties
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix())); // Set transformation matrix
    glFrontFace(GL_CCW); // Counter-clockwise vertex order

    glBegin(GL_TRIANGLES);

    for (Vertex* v : vertices.at(lod)) {
        glColor4fv(glm::value_ptr(getColorBasedOnId(getId())));
        glNormal3fv(glm::value_ptr(v->getNormal() * getScale()));
        glTexCoord2fv(glm::value_ptr(v->getTextureCoordinates() * getScale()));
        glVertex3fv(glm::value_ptr(v->getPosition() * getScale()));
    }
    glEnd();
    return true;
}

Eng::Material* Eng::Mesh::getMaterial() {
    return &material;
}

glm::vec4 Eng::Mesh::getColorBasedOnId(int id) {
    float r = static_cast<float>((id >> 16) & 0xFF) / 255.0f;
    float g = static_cast<float>((id >> 8) & 0xFF) / 255.0f;
    float b = static_cast<float>((id) & 0xFF) / 255.0f;
    return glm::vec4(r, g, b, 1.0f);
}

int ENG_API Eng::Mesh::test() {

   Eng::Material material("TestMaterial", glm::vec4(1.0), glm::vec4(1.0), glm::vec4(1.0), glm::vec4(1.0), 1.0);
   Eng::Texture texture("TestTexture");
   material.setTexture(&texture);

   Eng::Vertex vertex(glm::vec3(1.0), glm::vec3(1.0));

   Eng::Mesh mesh("TestMesh", material);

   return 0;
}