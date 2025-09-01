/**
 * @file		engine.cpp
 * @brief	Graphics engine main file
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

// C/C++:
#include <iostream>   
#include <source_location>

// FreeGLUT:   
#include <GL/freeglut.h>

// FreeImage
#include <FreeImage.h>



/////////////////////////
// RESERVED STRUCTURES //
/////////////////////////

/**
 * @brief Base class reserved structure (using PIMPL/Bridge design pattern https://en.wikipedia.org/wiki/Opaque_pointer).
 */
struct Eng::Base::Reserved
{
   // Flags:
   bool initFlag;

   // Internal vars:
   bool useZBuffer;
   bool mainLoopRunning;
   int windowId;
   float bgR;
   float bgG;
   float bgB;
   float bgA;

   OvoReader reader;
   List list;


   // Cameras
   int activeCamera;
   std::vector<Camera*> cameras;
   
   // Special Light
   bool light1_On;

   /**
    * Constructor.
    */
  
   Reserved()
      : initFlag(false), 
      useZBuffer(false),
      mainLoopRunning(false),  
      windowId(0),            
      bgR(0.0f),              
      bgG(0.0f),
      bgB(0.0f),
      bgA(0.0f),              
      activeCamera(0),
      light1_On(true)
   {
      cameras = std::vector<Camera*>();
      reader = OvoReader();
   }
};

/////////////
// STATIC //
///////////
glm::mat4 perspective;
glm::mat4 ortho;



////////////////////////
// BODY OF CLASS Base //
////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Constructor.
 */
ENG_API Eng::Base::Base() : reserved(std::make_unique<Eng::Base::Reserved>())
{
#ifdef _DEBUG   
    std::cout << "[+] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Destructor.
 */
ENG_API Eng::Base::~Base()
{
#ifdef _DEBUG
    std::cout << "[-] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Gets a reference to the (unique) singleton instance.
 * @return reference to singleton instance
 */
Eng::Base ENG_API &Eng::Base::getInstance()
{
    static Base instance;
    return instance;
}

 ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 /**
  * Initialization method. Call this before any other Eureka function.
  * @param argc argument count
  * @param argv array containing arguments
  * @param title FreeGlut window title
  * @param width window width
  * @param height window height
  * @return true on success, false on error
  */
  /////////////////
  // FOR TESTING //
  /////////////////
bool ENG_API Eng::Base::init(int argc, char** argv, const char* title, int width, int height)
{
    if (!reserved->initFlag) {
        reserved->initFlag = true;
        FreeImage_Initialise();

        // Init context:
        if (reserved->useZBuffer) {
            //glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
            glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
        }
        else {
            glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
        }

        glutInitWindowPosition(100, 100);
        glutInitWindowSize(width, height);

        glutInit(&argc, argv);

        glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

        if (reserved->useZBuffer) execZBufferSetup(); 

        Eng::Base::getInstance().reserved->windowId = glutCreateWindow(title);

        // Set callback functions
        glutDisplayFunc(displayCallback);

        // Enable Z-Buffer
        glEnable(GL_DEPTH_TEST);
        // Enable face culling
        glEnable(GL_CULL_FACE);
        // Enable smooth shading
        glShadeModel(GL_SMOOTH);
        // Enable texture
        glEnable(GL_TEXTURE_2D);
        // Enable normalize
        glEnable(GL_NORMALIZE); 
        
        std::cout << "[>] " << LIB_NAME << " initialized with FreeGLUT" << std::endl;
    }
    return reserved->initFlag;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Free internal components.
 * @return TF
 */
bool ENG_API Eng::Base::free()
{
    // Not initialized?
    if (!reserved->initFlag)
    {
        std::cout << "ERROR: engine not initialized" << std::endl;
        return false;
    }

   // Here you can properly dispose of any allocated resource (including third-party dependencies)...
   
   //Close open connection or free allocated memory 
   reserved->mainLoopRunning = false;

   //Release bitmap and FreeImage
   FreeImage_DeInitialise();
   // Done:
   std::cout << "[<] " << LIB_NAME << " deinitialized" << std::endl;
   reserved->initFlag = false;
   return true;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This callback is invoked each time the window gets resized (and once also when created).
 * @param width new window width
 * @param height new window height
 */
void ENG_API Eng::Base::reshapeCallback(int width, int height)
{
   glViewport(0, 0, width, height);
   glMatrixMode(GL_PROJECTION);
   //create a perspective matrix with a 45 degree field of view and a near and far plane
   perspective = glm::perspective(glm::radians(80.0f), (float)width / (float)height, 1.0f, 1000.0f);
   ortho = glm::ortho(0.0f, (float)width, 0.0f, (float)height, 1.0f, -1.0f);
   glLoadMatrixf(glm::value_ptr(perspective));
   glMatrixMode(GL_MODELVIEW);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function clears the contents off the frame leaving the background color.
 */
void ENG_API Eng::Base::clearWindow() { 
    // RGBA components
    glClearColor(getInstance().reserved->bgR, getInstance().reserved->bgG, getInstance().reserved->bgB, getInstance().reserved->bgA); 

    if (getInstance().reserved->useZBuffer) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
    else {
        glClear(GL_COLOR_BUFFER_BIT);
    }

}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This is the main rendering routine automatically invoked by FreeGLUT.
 */
void ENG_API Eng::Base::displayCallback()
{

   Eng::Base::getInstance().clearWindow();
   //////
   // 3D:

   // Set perpsective matrix:
   glMatrixMode(GL_PROJECTION);
   glLoadMatrixf(glm::value_ptr(perspective));
   glMatrixMode(GL_MODELVIEW);

   // Enable Z buffer if it's required
   if (Eng::Base::getInstance().reserved->useZBuffer) execZBufferSetup(); 

   //disable texturing
   glLoadMatrixf(glm::value_ptr(Eng::Base::getInstance().reserved->cameras.at(Eng::Base::getInstance().reserved->activeCamera)->getInverseCameraMat()));
   Eng::Base::getInstance().reserved->list.render(Eng::Base::getInstance().reserved->cameras.at(Eng::Base::getInstance().reserved->activeCamera)->getInverseCameraMat());
}

void ENG_API Eng::Base::addCamera(Camera* camera) {
    Eng::Base::getInstance().reserved->cameras.push_back(camera); 
} 

void ENG_API Eng::Base::loadScene(std::string pathName)
{
   Node* root = Eng::Base::getInstance().reserved->reader.readFile(pathName.c_str()); 
   reserved->list.addEntry(root);
}

void ENG_API Eng::Base::setActiveCamera(int num)
{
   reserved->activeCamera = num;
}

void ENG_API Eng::Base::disableLight1() {
    if (reserved->light1_On) {
        glDisable(GL_LIGHT1);
        reserved->light1_On = false;
    }
    else {
        glEnable(GL_LIGHT1);
        reserved->light1_On = true;
    }
}

Eng::Node ENG_API Eng::Base::loadNode(std::string pathName)
{
   Eng::Node* _node = reserved->reader.readFile(pathName.c_str());
   Eng::Node node = *_node;
   return node;
}

void ENG_API Eng::Base::addNode(Eng::Node node)
{
   Eng::Node* _node = new Eng::Node(node);
   reserved->list.addEntry(_node);
}

void ENG_API Eng::Base::writeOnScreen(std::string text, glm::vec3 color, glm::vec2 coord, int textType)
{
   // 2D
   // Set orthographic projection:
   glMatrixMode(GL_PROJECTION);
   glLoadMatrixf(glm::value_ptr(ortho));
   glMatrixMode(GL_MODELVIEW);
   glLoadMatrixf(glm::value_ptr(glm::mat4(1.0f)));

   // Write 2D text
   glDisable(GL_LIGHTING);
   glColor3f(color.x, color.y, color.z);
   glRasterPos2f(coord.x, coord.y);

   switch (textType) {
       case 1:
          glutBitmapString(GLUT_BITMAP_8_BY_13, (unsigned char*)text.c_str());
          break;
       case 2:
          glutBitmapString(GLUT_BITMAP_9_BY_15, (unsigned char*)text.c_str());
          break;
       case 3:
          glutBitmapString(GLUT_BITMAP_TIMES_ROMAN_10, (unsigned char*)text.c_str());
          break;
       case 4:
          glutBitmapString(GLUT_BITMAP_TIMES_ROMAN_24, (unsigned char*)text.c_str());
          break;
       case 5:
          glutBitmapString(GLUT_BITMAP_HELVETICA_10, (unsigned char*)text.c_str());
          break;
       case 6:
          glutBitmapString(GLUT_BITMAP_HELVETICA_12, (unsigned char*)text.c_str());
          break;
       case 7:
          glutBitmapString(GLUT_BITMAP_HELVETICA_18, (unsigned char*)text.c_str());
          break;
   }

   // Re-enable lighting
   glEnable(GL_LIGHTING);
}

void ENG_API Eng::Base::startTimer(void(*func)(int), int time)
{
   glutTimerFunc(time, func, 0);
}

Eng::List ENG_API* Eng::Base::getList()
{
   return &reserved->list;
}

bool ENG_API Eng::Base::clearList() {
   for (int i = 0; i < reserved->list.size(); i++) {
      reserved->list.popEntry();
   }
   
   return true;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This callback connects the given function handler with the glutKeyboardFunc function.
 * @param func function handler
 * @param key pressed key character
 * @param x mouse x position relative to the window when the key gets pressed
 * @param y mouse y position relative to the window when the key gets pressed
 */
void ENG_API Eng::Base::setKeyboardCallback(void (*func)(unsigned char key, int x, int y)) {
   glutKeyboardFunc(func);
}

void ENG_API Eng::Base::removeObjectPickedCallback() {
   // Disables the generation of mouse callbacks
   glutMouseFunc(NULL);
}

void ENG_API Eng::Base::setObjectPickedCallback(void (func)(Node* n, bool mousePressed)) {
   static std::function<void(int, int)> lambdaWrapper = [func](int x, int y) {
      if (x == -1 && y == -1)
         return func(nullptr, false); //Se le coordinate (x, y) sono -1, significa che il mouse è stato rilasciato, quindi la funzione getPickedObject viene chiamata con un oggetto nullo e un flag false (indicando che il clic è terminato).

      glDisable(GL_LIGHTING);
      glDisable(GL_TEXTURE_2D);
      glViewport(0, 0, glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));

      glMatrixMode(GL_PROJECTION);
      glLoadMatrixf(glm::value_ptr(perspective));
      glMatrixMode(GL_MODELVIEW);
      glLoadMatrixf(glm::value_ptr(Eng::Base::getInstance().reserved->cameras.at(Eng::Base::getInstance().reserved->activeCamera)->getInverseCameraMat())); 

      Eng::Base::getInstance().reserved->list.render(Eng::Base::getInstance().reserved->cameras.at(Eng::Base::getInstance().reserved->activeCamera)->getInverseCameraMat()), (void*)true;  //, (void*)true


      unsigned char pixel[4];
      glReadPixels(x, glutGet(GLUT_WINDOW_HEIGHT) - y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);

      glEnable(GL_LIGHTING);
      glEnable(GL_TEXTURE_2D);

      int id = (pixel[0] << 16) | (pixel[1] << 8) | (pixel[2] << 0);
      Eng::Node* n = Eng::Base::getInstance().reserved->list.getObjectById(id); 
      if (n != nullptr) {
         return func(n, true);//Se è stato trovato un oggetto corrispondente all'ID, viene chiamata la funzione func (engine->getPickedObject()) passando l'oggetto (n) e un flag true che indica che l'oggetto è stato selezionato.
      }
      return func(nullptr, false);
   };
   
   //call lambdaWrapper when mouse left button is pressed

   // Static function to act as a callback for GLUT
   static auto mouseCallback = [](int button, int state, int x, int y) { 
       if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) { 
           Eng::Base::getInstance().clearWindow(); 
           lambdaWrapper(x, y); 
       }
       if (button == GLUT_LEFT_BUTTON && state == GLUT_UP) { 
           lambdaWrapper(-1, -1); //Guarda commento sopra 
       }
   };

   // Register the static function with GLUT
   glutMouseFunc(mouseCallback);

}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This callback connects the given function handler with the glutSpecialFunc function.
 * @param func function handler
 * @param key pressed key integer
 * @param x mouse x position relative to the window when the key gets pressed
 * @param y mouse y position relative to the window when the key gets pressed
 */
void ENG_API Eng::Base::setSpecialCallback(void (*func)(int key, int x, int y)) {
   glutSpecialFunc(func);
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function sets the frames background color.
 * @param r red rgba color component
 * @param g green rgba color component
 * @param b blue rgba color component
 * @param a alpha rgba color component
 */
void ENG_API Eng::Base::setBackgroundColor(float r, float g, float b, float a) {
   reserved->bgR = r;
   reserved->bgG = g;
   reserved->bgB = b;
   reserved->bgA = a;
}

void ENG_API Eng::Base::setWindowResizeHandler(void(*func)(int, int))
{
   glutReshapeFunc(func);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function defines if the engine is still running.
 * @return true on running status, false on stop status
 */
bool ENG_API Eng::Base::isRunning() {
   return reserved->mainLoopRunning;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function swaps the buffers to display.
 */
void ENG_API Eng::Base::swapBuffers() {
   glutSwapBuffers();
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function starts the engine activating the glutMainLoop.
 */
void ENG_API Eng::Base::start() {
    reserved->mainLoopRunning = true;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function defines if the Z-buffer will be used.
 * @param status boolean that defines useZBuffer's value
 */
void ENG_API Eng::Base::setZBufferUsage(bool status) {
   reserved->useZBuffer = status;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function forces a rendering refresh.
 */
void ENG_API Eng::Base::postWindowRedisplay() {
   // Force rendering refresh
   glutPostWindowRedisplay(reserved->windowId);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function sets up the z-buffer.
 */
void ENG_API Eng::Base::execZBufferSetup() {
   glEnable(GL_DEPTH_TEST);
   glClearDepth(1.0f);
   glDepthFunc(GL_LESS);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function calls the glutMainLoopEvent (instead of using glutMainLoop that blocks the whole program).
 */
void ENG_API Eng::Base::update() {
   glutMainLoopEvent();
}

void ENG_API Eng::Base::executeTests() {
   //runTests();
}

void ENG_API Eng::Base::refreshAndSwapBuffers()
{
   glutPostWindowRedisplay(reserved->windowId);
   glutSwapBuffers();
}