#pragma once

/**
 * @file	DirectionalLight.h
 * @brief	Definition of the DirectionalLight class.
 *
 * This file contains the declaration of the DirectionalLight class,
 * which represents a directional light source in a scene. It inherits
 * from the base Light class.
 *
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorniy (C) SUPSI [alex.chorniy@student.supsi.ch]
 */

 /////////////////////////////
 // DirectionalLight CLASS //
 ///////////////////////////

#ifndef DIRECTIONAL_LIGHT
#define DIRECTIONAL_LIGHT

 /**
  * @brief Directional Light class.
  *
  * This class represents a directional light source in a scene.
  * It inherits from the base Light class.
  */
class DirectionalLight : public Eng::Light {

public:
    /**
     * @brief Constructor for the DirectionalLight class.
     *
     * @param name The name of the directional light.
     * @param lightNumber The light number associated with the directional light.
     * @param ambient The ambient color of the directional light.
     * @param diffuse The diffuse color of the directional light.
     * @param specular The specular color of the directional light.
     */
	DirectionalLight(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular);

    /**
     * @brief Destructor for the DirectionalLight class.
     */
	~DirectionalLight() {};

public:

    /**
     * @brief Render function for the directional light.
     *
     * This function renders the directional light based on the given transformation matrix.
     *
     * @param transform The transformation matrix for rendering the light.
     * @return A boolean indicating the success of the rendering operation.
     */
	bool render(glm::mat4 transform) override;

    /**
     * @brief Set the transformation matrix for the directional light.
     *
     * @param transform The new transformation matrix for the directional light.
     */
    void setTransform(glm::mat4 transform) override;
};

#endif


