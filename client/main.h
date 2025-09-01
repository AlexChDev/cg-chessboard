#pragma once

/**
 * @file	main.h
 * @brief	Header file for the main class
 *
 *
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorniy (C) SUPSI [alex.chorniy@student.supsi.ch]
 */

// Library header:
#include "engine.h" 
#include <string>
#include <glm/glm.hpp>

/**
 * @brief   Determines the row in the position matrix of the chessboard.
 * @param   squareName SquareName
 */
int determineRowFromSquare(const std::string& squareName);

/**
 * @brief   Determines the col in the position matrix of the chessboard.
 * @param   squareName SquareName
 */
int determineColumnFromSquare(const std::string& squareName);

/**
 * @brief   Load the position matrix of the chessboard.
 */
void loadBoardSquares();

/**
 * @brief   Determine the position of the piece's row in the chessboard matrix.
 * @param   pieceName PieceName
 */
int determineRowFromPiece(const std::string& pieceName);

/**
 * @brief   Determine the position of the piece's col in the chessboard matrix.
 * @param   pieceName PieceName
 */
int determineColumnFromPiece(const std::string& pieceName);

/**
 * @brief   Load piece's in the chessboard matrix.
 */
void loadChessPieces();

/**
 * @brief   Retrieves pawn data based on the given ID.
 * @param   id The identifier for the pawn.
 * @return  The data associated with the pawn identified by the ID (i, j, color).
 */
std::vector<int> getPawnsDataFromId(unsigned int id);

/**
 * @brief   Perform actions based on picked object and mouse state.
 * @param   n The picked node.
 * @param   mousePressed The state of the mouse button.
 */
void getPickedObject(Eng::Node* n, bool mousePressed);

/**
 * @brief   Makes the specified object blink.
 * @param   obj Pointer to the object (node) that should blink.
 */
void makeObjectBlink(Eng::Node* obj);

/**
 * @brief   Update the blinking effect.
 * @param   value The update value.
 */
void updateBlinking(int value);


/**
 * @brief   Get the separator string.
 * @return  The separator string.
 */
std::string getSeparator();

/**
 * @brief   Handle window resize events.
 * @param   w The new width of the window.
 * @param   h The new height of the window.
 */
void handleWindowResize(int, int);

/**
* @brief   Update the frames per second (FPS) display.
* @param   value The update value.
*/
void updateFPS(int value);

/**
 * @brief   Load camera configurations.
 */
void loadCameras();

/**
 * @brief   Rotate the camera based on the given value.
 * @param   value The rotation value.
 */
void rotateCamera(int value);

/**
 * @brief   Rotate the PointLight around the center.
 * @param   value The rotation value.
 */
void moveLight(int value);

/**
 * @brief   Rotates the camera around the center in an orbital path based on the given value.
 * @param   value The rotation value, which determines the angular step for the camera's movement.
 */
void orbitRotateCamera(int value);

/**
 * @brief Prints the position of the given 3D vector (DEBUG).
 * @param v The 3D vector representing the position to be printed.
 */
void printPosition(const glm::vec3& v); 

/**
 * @brief   Callback function for special keys.
 * @param   key The pressed key.
 * @param   x The x-coordinate of the mouse.
 * @param   y The y-coordinate of the mouse.
 */
void specialCallback(int key, int x, int y);

/**
 * @brief Reverts the last action or operation.
 */
void undo(); 

/**
 * @brief Re-applies the last undone action or operation.
 */
void redo(); 

/**
 * @brief   Callback function for regular keyboard keys.
 * @param   key The pressed key.
 * @param   x The x-coordinate of the mouse.
 * @param   y The y-coordinate of the mouse.
 */
void keyboardCallback(unsigned char key, int x, int y);

/**
 * @brief   Initialize the application.
 * @param   argc The number of command line arguments.
 * @param   argv The array of command line arguments.
 */
void init(int argc, char* argv[]);