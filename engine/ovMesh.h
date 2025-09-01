#pragma once

/**
 * @file    ov_mesh.h
 * @brief   Stripped-down redefinition of OvMesh.
 *
 * This file contains a simplified version of the OvMesh class, focusing on the Subtype enumeration.
 * It defines different subtypes of meshes, including DEFAULT, NORMALMAPPED, and TESSELLATED.
*
* @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
* @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
* @author	Alex Chorny (C) SUPSI [alex.chorny@student.supsi.ch]
*/

/**
 * @brief Stripped-down redefinition of OvMesh (just for the subtypes).
 */
class OvMesh
{
public:
    /**
     * @brief Enumeration representing the kind of mesh.
     */
    enum class Subtype : int
    {
        DEFAULT = 0,        ///< Default mesh type.
        NORMALMAPPED,       ///< Normal-mapped mesh type.
        TESSELLATED,        ///< Tessellated mesh type.
        LAST                ///< Terminator to indicate the last subtype.
    };
};
