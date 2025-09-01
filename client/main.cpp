/**
 * @file		main.cpp
 * @brief	Client application (that uses the graphics engine)
 *
 * @author	Gabriele Franzetti (C) SUPSI [gabriele.franzetti@student.supsi.ch]
 * @author	Davide Maira (C) SUPSI [davide.maira@student.supsi.ch]
 * @author	Alex Chorny (C) SUPSI [alex.chorny@student.supsi.ch]
 */



//////////////
// #INCLUDE //
//////////////



// C/C++:
#include <iostream>
#include <stack>
#include "main.h"
#include <glm/gtx/string_cast.hpp>

/*
// Trick to force discrete GPU usage on some HW vendors:
extern "C"
{
	__declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
*/

//Costant
#define PLAYGROUND_SIZE 8

//Matrixes
std::pair<int, unsigned int> matrix[PLAYGROUND_SIZE][PLAYGROUND_SIZE];
std::pair<bool, unsigned int> board[PLAYGROUND_SIZE][PLAYGROUND_SIZE];

// Singleton instance
Eng::Base& eng = Eng::Base::getInstance();

// Initial window size:
int width = 640;
int height = 400;

// Fps calculation
int fps;
int fc;
int numberOfMoves = 0;

// Object blinking vars
glm::vec4 lastObjectEmission;
static float range = 1.0f;
static float step = .01f;
static float blinkStep = 0.0f;
bool blink = false;
bool blinkerTimerStarted = false;

//Object vars
Eng::Node* pickedObject = nullptr;

//Other vars
Eng::Camera* cameras[5];

/////////////
// METHODS //
////////////

// Funzione per determinare la riga in base al nome del quadrato
int determineRowFromSquare(const std::string& squareName) {
	// Il nome del quadrato è formato come "BoxXY", dove X è la riga e Y la colonna
	if (squareName.length() == 5 && squareName[0] == 'B' && squareName[1] == 'o' && squareName[2] == 'x') {
		// Estrai la riga dalla parte finale del nome (terzo carattere) e la colonna (quarto carattere)
		return squareName[3] - '0';  // Converte il carattere in un numero (riga)
	}
	return -1; // Non è Box
}

// Funzione per determinare la colonna in base al nome del quadrato
int determineColumnFromSquare(const std::string& squareName) {
	if (squareName.length() == 5 && squareName[0] == 'B' && squareName[1] == 'o' && squareName[2] == 'x') {
		return squareName[4] - '0';  // Estrae la colonna come numero
	}
	return -1; // Non è Box
}

// Funzione per caricare i quadrati sulla scacchiera
void loadBoardSquares() {
	for (int i = 0; i < eng.getList()->size(); i++) {
		std::string nodeName = eng.getList()->getObject(i)->getName();

		if (nodeName.find("Box") != std::string::npos) {
			int row = determineRowFromSquare(nodeName);
			int col = determineColumnFromSquare(nodeName);
			// Assegnare il pezzo alla posizione corretta
			if (row != -1 && col != -1) {
				if (row == 0 || row == 1 || row == 6 || row == 7) {
					board[row][col].first = true;
				}
				else {
					board[row][col].first = false;
				}
				
				board[row][col].second = eng.getList()->getObject(i)->getId();
			}
		}
	}
	/* Debug
	for (int i = 0; i < 8; i++) {  
		for (int j = 0; j < 8; j++) {  
			std::cout << "board[" << i << "][" << j << "].second = "
				<< board[i][j].second << " " << board[i][j].first <<" "<<eng.getList()->getObjectById(board[i][j].second)->getName() << std::endl;
		}
	}*/
}

int determineRowFromPiece(const std::string& pieceName) {
	if (pieceName.find("Pawn") != std::string::npos || pieceName.find("King") != std::string::npos || pieceName.find("Rook") != std::string::npos) {
		return pieceName[9] - '0';
	} 
	
	if (pieceName.find("Queen") != std::string::npos) {
		return pieceName[10] - '0';
	}
	
	if (pieceName.find("Bishop") != std::string::npos || pieceName.find("Knight") != std::string::npos) {
		return pieceName[11] - '0';
	}
	
	return -1; // Nessuno scacco 
}

// Funzione per determinare la colonna in base al nome del pezzo
int determineColumnFromPiece(const std::string& pieceName) {
	if (pieceName.find("Pawn") != std::string::npos || pieceName.find("King") != std::string::npos || pieceName.find("Rook") != std::string::npos) {
		return pieceName[10] - '0';
	}

	if (pieceName.find("Queen") != std::string::npos) {
		return pieceName[11] - '0';
	}

	if (pieceName.find("Bishop") != std::string::npos || pieceName.find("Knight") != std::string::npos) {
		return pieceName[12] - '0';
	}
	return -1; // Nessuno Scacco
}

void loadChessPieces() {
	
	for (int i = 0; i < eng.getList()->size(); i++) {
		std::string nodeName = eng.getList()->getObject(i)->getName();

		// Determinare il colore (bianco o nero) del pezzo
		int color = (nodeName.find("White") != std::string::npos) ? 1 : -1;

		// Posizione sulla scacchiera:
		int row = determineRowFromPiece(nodeName);
		int col = determineColumnFromPiece(nodeName);
		// Assegnare il pezzo alla posizione corretta
		if ((row != -1 && col != -1)&&(row< PLAYGROUND_SIZE && col< PLAYGROUND_SIZE)) {
			matrix[row][col].first = color;
			matrix[row][col].second = eng.getList()->getObject(i)->getId();
		}
	}

	/* Debug
	for (int i = 0; i < 8; i++) {  
		for (int j = 0; j < 8; j++) {  
			std::cout << "matrix[" << i << "][" << j << "].second = "
				<< matrix[i][j].second << " "<< matrix[i][j].first <<" " ;  
			if (matrix[i][j].second != 0)
				std::cout << eng.getList()->getObjectById(matrix[i][j].second)->getName();
			std::cout << std::endl;
		}
	}*/
}


std::vector<int> getPawnsDataFromId(unsigned int id) {
	std::vector<int> results(3, 0);

	for (int i = 0; i < PLAYGROUND_SIZE; i++) {
		for (int j = 0; j < PLAYGROUND_SIZE; j++) {
			if (matrix[i][j].second == id) {
				results[0] = i;
				results[1] = j;
				results[2] = matrix[i][j].first;	// black/white
				return results;
			}
		}
	}

	return {};
}

void getPickedObject(Eng::Node* n, bool mousePressed) {
	if (n != nullptr && mousePressed) {
		if (pickedObject != nullptr) {
			((Eng::Mesh*)pickedObject)->getMaterial()->setEmission(lastObjectEmission);
		}
		lastObjectEmission = ((Eng::Mesh*)n)->getMaterial()->getEmission();
		pickedObject = n;

		// Start blinker timer if it isn't already running
		if (!blinkerTimerStarted) {
			eng.startTimer(updateBlinking, 10);
			blinkerTimerStarted = true;
		}
	}
}

void makeObjectBlink(Eng::Node* obj) {

	if (!(obj->getName().find("White") != std::string::npos || obj->getName().find("Black") != std::string::npos)) return;

	step = 0.02f;

	if (blink) {
		blinkStep += step;
		if (blinkStep > range)
			blink = false;
	}
	else {
		blinkStep -= step;
		if (blinkStep < 0.0f)
			blink = true;
	}

	((Eng::Mesh*)obj)->getMaterial()->setEmission(glm::vec4(blinkStep, blinkStep, blinkStep, 1.0f));
}

void updateBlinking(int value) {
	makeObjectBlink(pickedObject);
	eng.startTimer(updateBlinking, 15);
}

// Get the right separator depending on the OS this program runs on
std::string getSeparator() {
#ifdef _WIN32
	return "\\";
#else
	return "/";
#endif
}

void handleWindowResize(int w, int h) {
	width = w;
	height = h;
	eng.reshapeCallback(w, h);
}

void updateFPS(int val) {
	fps = fc;
	fc = 0;
	eng.startTimer(updateFPS, 1000);
}

//CAMERA
void loadCameras() {

	//Black Player
	Eng::Camera* c1 = new Eng::Camera("camera1");
	c1->setUserTransform(-3.0f, 5.5f, 0.0f, -45.0f, -90.0f, 0.0f);
	
	//White Player
	Eng::Camera* c2 = new Eng::Camera("camera2");
	c2->setUserTransform(3.0f, 5.5f, 0.0f, -45.0f, 90.0f, 0.0f);

	//Down view
	Eng::Camera* c3 = new Eng::Camera("camera3");
	c3->setUserTransform(0.0f, 7.0f, 0.0f, -90.0f, 0.0f, 0.0f);

	//Fixed camera with rotation
	Eng::Camera* c4 = new Eng::Camera("camera4");
	c4->setUserTransform(5.0f, 6.0f, 5.0f, 0.0, 0.0f, 0);

	//Orbit movement
	Eng::Camera* c5 = new Eng::Camera("camera5");
	c5->setUserTransform(5.0f, 6.0f, 5.0f, -10.0, 45.0f, 0);

	eng.addCamera(c1);
	eng.addCamera(c2);
	eng.addCamera(c3);
	eng.addCamera(c4);
	eng.addCamera(c5);

	cameras[0] = c1;
	cameras[1] = c2;
	cameras[2] = c3;
	cameras[3] = c4;
	cameras[4] = c5;

	eng.setActiveCamera(0);
}

void rotateCamera(int value)
{
	static bool rotationSense = false;
	static float angle = 0.0f;
	glm::mat4 currentTransform = cameras[3]->getTransform();
	float rotation = (rotationSense) ? -0.002f : 0.002f;

	currentTransform = glm::rotate_slow(currentTransform, rotation, glm::vec3(0.0f, 1.0f, 0.0f));
	cameras[3]->setTransform(currentTransform);

	if (angle > 1.5)
		rotationSense = true;
	else if (angle < 0.0f)
		rotationSense = false;
	angle += rotation;

	// Restart timer
	eng.startTimer(rotateCamera, 10);
}

void moveLight(int value)
{
	static float angle = 0.0f;
	const float radius = 15.0f;
	const float speed = 0.02f;
	const glm::vec3 center(0.0f, 20.0f, 0.0f);
	angle += speed;
	if (angle > glm::two_pi<float>()) {
		angle -= glm::two_pi<float>();
	}
	glm::vec3 newPosition = center + glm::vec3(radius * cos(angle), 0.0f, radius * sin(angle));
	Eng::Base& eng = Eng::Base::getInstance();
	Eng::Light* light = dynamic_cast<Eng::Light*>(eng.getList()->getObject(1));
	light->setIntensity(2.0f);
	if (!light) {
		std::cerr << "Errore: impossibile trovare una luce con ID 0." << std::endl;
		return;
	}
	light->setWorldPosition(newPosition);



	eng.startTimer(moveLight, 100); 
}



void orbitRotateCamera(int value)
{
	static float angle = 0.0f;
	float rotationStep = 0.002f;  // Direzione di rotazione costante, in senso orario

	angle += rotationStep;

	// Assicura una rotazione continua
	if (angle > glm::radians(360.0f))
		angle -= glm::radians(360.0f);

	// Parametri orbitali della camera
	float radius = 7.0f;
	float cameraX = radius * cos(angle);
	float cameraZ = radius * sin(angle);
	float cameraY = 8.0f; // altezza costante

	// posizione della camera (x, y, z) e il target (0, 0, 0)
	glm::vec3 cameraPos(cameraX, cameraY, cameraZ);
	glm::vec3 target(0.0f, 0.0f, 0.0f);  // Punto al centro della scena

	// Calcolo della direzione della vista (vecchia direzione di orientamento)
	glm::vec3 direction = glm::normalize(target - cameraPos);

	// Crea una matrice di trasformazione della camera con la funzione setUserTransform
	// Impostiamo l'orientamento della camera con l'angolo di rotazione

	cameras[4]->setUserTransform(cameraPos.x, cameraPos.y, cameraPos.z,
		-35.0f, // rotazione attorno asse X 
		glm::degrees(atan2(-direction.x, -direction.z)),  // Yaw (yaw)
		0.0f);  // Non serve roll (rotazione laterale)

	// Restart del timer per aggiornamenti continui
	eng.startTimer(orbitRotateCamera, 10);
}



///////////////
// CALLBACKS //
///////////////

void printPosition(const glm::vec3& v) {
	std::cout << "(" << v.x << ", " << v.y << ", " << v.z << ")" << std::endl;


	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++) {
			std::cout <<  matrix[i][j].first <<" ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

/**
 * Structure to save chess movements  
 */

struct MoveData {
	unsigned int id;
	int prevI, prevJ;   // Previous position of the piece 
	int newI, newJ;     // Next piece position
	int color;         // Color of the piece   
	Eng::Node* removedPiece; // Node removed, if present
	int removedPieceI, removedPieceJ; // Position of the removed piece 
	bool removed;       // Flag indicating whether a piece was removed
	int colorR;         // Color of the removed piece

	MoveData(unsigned int id, int prevI, int prevJ, int newI, int newJ, int color, Eng::Node* removedPiece = nullptr, int removedPieceI = 0, int removedPieceJ = 0, bool removed = false, int colorR=0)
		: id(id), prevI(prevI), prevJ(prevJ), newI(newI), newJ(newJ), color(color), removedPiece(removedPiece), removedPieceI(removedPieceI), removedPieceJ(removedPieceJ), removed(removed), colorR(colorR){}
};

//Stack for the Undo/Redo 
std::stack<MoveData> undoStack;
std::stack<MoveData> redoStack;

/**
 * @brief  Move piece.
 * @param x and y initial position of the piece in the matrix 
 * @param i and j final position of the piece in the matrix 
 * @param d color of the Piece 
 */
void movePiece(int i, int j, int d, int x, int y, MoveData& moveData, glm::vec3& worldPosition) {
	if (!board[i][j].first || (board[i][j].first && d != matrix[i][j].first)) {
		if (board[i][j].first && d != matrix[i][j].first) {
			moveData.removed = true;
			moveData.removedPiece = eng.getList()->getObjectById(matrix[i][j].second);
			moveData.removedPieceI = i;
			moveData.removedPieceJ = j;
			moveData.colorR = matrix[i][j].first;
			int shadowId = eng.getList()->getObjectById(matrix[i][j].second)->getChildAt(0)->getId();
			eng.getList()->removeById(shadowId);
			eng.getList()->removeById(matrix[i][j].second);
			matrix[i][j].first = 0;
			matrix[i][j].second = 0;
		}
		worldPosition.x = eng.getList()->getObjectById(board[i][j].second)->getWorldPosition().x;
		worldPosition.z = eng.getList()->getObjectById(board[i][j].second)->getWorldPosition().z;
		moveData.newI = i;
		moveData.newJ = j;
		// Move position matrix elements
		board[x][y].first = false;
		board[i][j].first = true;
		matrix[x][y].second = 0;
		matrix[i][j].first = matrix[x][y].first;
		matrix[i][j].second = pickedObject->getId();
		matrix[x][y].first = 0;
		numberOfMoves++;
		std::cout << "New Position:" << std::endl;
		printPosition(worldPosition);
	}
}

/**
 * This callback gets invoked when a special character on the keyboard gets pressed.
 * @param key pressed keyboard key as integer
 * @param x mouse x position relative to the window when the key gets pressed
 * @param y mouse y position relative to the window when the key gets pressed
 */
void specialCallback(int key, int x, int y) {
	while (!redoStack.empty()) {
		redoStack.pop();  // Removes the element at the top of the stack until it is empty
	}
	// Retrieve data from selected pawn
	if (pickedObject == nullptr) return;

	std::vector<int> pawnData = getPawnsDataFromId(pickedObject->getId());
	if (pawnData.empty()) return;

	//convert to int array
	int i = pawnData[0];
	int j = pawnData[1];
	int d = pawnData[2];


	glm::vec3 worldPosition = pickedObject->getWorldPosition();

	//  Saving Status for Undo
	MoveData moveData(pickedObject->getId(),i, j, i, j, d);  // Initialize with current position
	moveData.removed = false;

	switch (key) {
	case 100:	// Left arrow

		if (d != 1 && j != 0) {
			movePiece(i, j - 1, d, i, j, moveData, worldPosition);
		}
		else if (d == 1 && j != PLAYGROUND_SIZE - 1) {
			movePiece(i, j + 1, d, i, j, moveData, worldPosition);
		}
		break;
	case 102:	// Right arrow
		if (d != 1 && j != PLAYGROUND_SIZE - 1) {
			movePiece(i, j + 1, d, i, j, moveData, worldPosition);
		}
		else if (d == 1 && j != 0) {
			movePiece(i, j - 1, d, i, j, moveData, worldPosition);
		}
		break;
	case 101:	// Up arrow
		if (d != 1 && i != PLAYGROUND_SIZE - 1) {
			movePiece(i + 1, j, d, i, j, moveData, worldPosition);
		}
		else if (d == 1 && i != 0) {
			movePiece(i - 1, j, d, i, j, moveData, worldPosition);
		}
		break;
	case 103:	// Down arrow
		if (d != 1 && i != 0) {
			movePiece(i - 1, j, d, i, j, moveData, worldPosition);
		}
		else if (d == 1 && i != PLAYGROUND_SIZE - 1) {
			movePiece(i + 1, j, d, i, j, moveData, worldPosition);
		}
		break;
	}
	
	if(!((moveData.prevI == moveData.newI) && (moveData.prevJ == moveData.newJ)))
		undoStack.push(moveData);

	pickedObject->setWorldPosition(worldPosition);
	eng.postWindowRedisplay();
}

void undo() {
	if (undoStack.empty()) return;
	numberOfMoves--;
	// Prendi l'ultimo movimento dalla pila Undo
	MoveData lastMove = undoStack.top();
	undoStack.pop();
	redoStack.push(lastMove);

	// Ripristina la posizione del pezzo
	glm::vec3 worldPosition = eng.getList()->getObjectById(lastMove.id)->getWorldPosition();
	worldPosition.x = eng.getList()->getObjectById(board[lastMove.prevI][lastMove.prevJ].second)->getWorldPosition().x;
	worldPosition.z = eng.getList()->getObjectById(board[lastMove.prevI][lastMove.prevJ].second)->getWorldPosition().z;
	eng.getList()->getObjectById(lastMove.id)->setWorldPosition(worldPosition);

	// Ripristina la matrice e la scacchiera
	board[lastMove.newI][lastMove.newJ].first = false;
	board[lastMove.prevI][lastMove.prevJ].first = true;
	matrix[lastMove.newI][lastMove.newJ].second = 0;
	matrix[lastMove.newI][lastMove.newJ].first = 0;
	matrix[lastMove.prevI][lastMove.prevJ].second = lastMove.id;
	matrix[lastMove.prevI][lastMove.prevJ].first = lastMove.color;

	// Se un pezzo è stato rimosso, ripristinalo
	if (lastMove.removed) {
		board[lastMove.removedPieceI][lastMove.removedPieceJ].first = true;
		matrix[lastMove.removedPieceI][lastMove.removedPieceJ].first = lastMove.colorR;
		matrix[lastMove.removedPieceI][lastMove.removedPieceJ].second = lastMove.removedPiece->getId();
		eng.getList()->addNode(lastMove.removedPiece);
		eng.getList()->addNode(lastMove.removedPiece->getChildAt(0));
	}
	std::cout << "New Position:" << std::endl;
	printPosition(worldPosition);

	eng.postWindowRedisplay();
}

void redo() {
	if (redoStack.empty()) return;
	numberOfMoves++;
	// Prendi l'ultimo movimento dalla pila Redo
	MoveData lastMove = redoStack.top();
	redoStack.pop();
	undoStack.push(lastMove);

	// Ripristina la posizione del pezzo
	glm::vec3 worldPosition = eng.getList()->getObjectById(lastMove.id)->getWorldPosition();
	worldPosition.x = eng.getList()->getObjectById(board[lastMove.newI][lastMove.newJ].second)->getWorldPosition().x;
	worldPosition.z = eng.getList()->getObjectById(board[lastMove.newI][lastMove.newJ].second)->getWorldPosition().z;
	eng.getList()->getObjectById(lastMove.id)->setWorldPosition(worldPosition);

	// Ripristina la matrice e la scacchiera
	board[lastMove.prevI][lastMove.prevJ].first = false;
	board[lastMove.newI][lastMove.newJ].first = true;
	matrix[lastMove.prevI][lastMove.prevJ].second = 0;
	matrix[lastMove.prevI][lastMove.prevJ].first = 0;
	matrix[lastMove.newI][lastMove.newJ].second = lastMove.id;
	matrix[lastMove.newI][lastMove.newJ].first = lastMove.color;

	// Se un pezzo è stato rimosso, rimuovilo
	if (lastMove.removed) {
		eng.getList()->removeById(lastMove.removedPiece->getChildAt(0)->getId());
		eng.getList()->removeById(lastMove.removedPiece->getId());
	}
	std::cout << "New Position:" << std::endl;
	printPosition(worldPosition);

	eng.postWindowRedisplay();
}


void keyboardCallback(unsigned char key, int x, int y) {
	switch (key) {
	case '1':
		eng.setActiveCamera(0);
		break;
	case '2':
		eng.setActiveCamera(1);
		break;
	case '3':
		eng.setActiveCamera(2);
		break;
	case '4':
		eng.setActiveCamera(3);
		break;
	case '5':
		eng.setActiveCamera(4);
		break;
	case 'u':
		undo();
		break;
	case 'r':
		redo();
		break;
	case 'n':
		
		while (!undoStack.empty()) {
			undo();
		}
		loadChessPieces();
		loadBoardSquares();
		numberOfMoves = 0; 
		while (!redoStack.empty()) {
			redoStack.pop();  // Removes the element at the top of the stack until it is empty
		}

		/* alternative to re-downloading the whole scene (In place of the code from line 635 to 643)*/
		/*
		if (eng.clearList()) {
			eng.loadScene(".." + getSeparator() + "scene" + getSeparator() + "BoardTest1.ovo");

			loadChessPieces();
			loadBoardSquares();
			numberOfMoves = 0;
			while (!redoStack.empty()) {
				redoStack.pop();  // Removes the element at the top of the stack until it is empty
			}
			while (!undoStack.empty()) {
				undoStack.pop();  // Removes the element at the top of the stack until it is empty
			}
		}
		*/
		break;
	case 'h':
		eng.disableLight1();
		break;
	}

	eng.postWindowRedisplay();
}


void init(int argc, char* argv[]) {

	eng.setZBufferUsage(true);

	eng.init(argc, argv, "Chess", width, height);

	loadCameras();

	eng.loadScene(".." + getSeparator() + "scene" + getSeparator() + "BoardTest1.ovo");

	loadChessPieces();
	loadBoardSquares();
	
	eng.setKeyboardCallback(keyboardCallback);
	eng.setWindowResizeHandler(handleWindowResize); 

	eng.setSpecialCallback(specialCallback);

	eng.setObjectPickedCallback(getPickedObject); 

	eng.setBackgroundColor(0.02f, 0.01f, 0.3f, 1.0f);

	eng.start();
	eng.startTimer(updateFPS, 1000);
	eng.startTimer(moveLight, 100);
}

//////////
// MAIN //
//////////

/**
 * Application entry point.
 * @param argc number of command-line arguments passed
 * @param argv array containing up to argc passed arguments
 * @return error code (0 on success, error code otherwise)
 */
int main(int argc, char *argv[])
{
   init(argc, argv);

   // Credits:
   std::cout << "Client application example, Gabriele Franzetti (C) SUPSI, Davide Maira (C) SUPSI, Alex Chorniy (C) SUPSI" << std::endl;
   std::cout << std::endl;

   eng.startTimer(rotateCamera, 10);
   eng.startTimer(orbitRotateCamera, 10); 

   while (eng.isRunning()) {
		eng.update();

		eng.writeOnScreen("Commands:", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(10.0f, height - 15.0f), 7);
		eng.writeOnScreen("[1]: Black player", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 30.0f), 6);
		eng.writeOnScreen("[2]: White player", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 45.0f), 6);
		eng.writeOnScreen("[3]: Down view", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 60.0f), 6);
		eng.writeOnScreen("[4]: Fixed camera with rotation", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 75.0f), 6);
		eng.writeOnScreen("[5]: Orbit movement", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 90.0f), 6);

		eng.writeOnScreen("[u]: Undo", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 105.0f), 6);
		eng.writeOnScreen("[r]: Redo", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 120.0f), 6);
		eng.writeOnScreen("[n]: New", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 135.0f), 6);
		eng.writeOnScreen("[h]: Turn Red Light ON/OFF", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 150.0f), 6);
		eng.writeOnScreen("[Click+Arrows]: Move selected chess piece", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 165.0f), 6);

		eng.writeOnScreen("FPS: " + std::to_string(fps), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(10.0f, height - 190.0f), 6);
		eng.writeOnScreen("Number of moves: " + std::to_string(numberOfMoves), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(10.0f, height - 210.0f), 6);


		eng.refreshAndSwapBuffers();
		fc++;
   }

   // Release engine:
   eng.free();

   // Done:
   std::cout << "\n[application terminated]" << std::endl;
   return 0;
}
