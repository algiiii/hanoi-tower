/**
 * @file		engine.cpp
 * @brief	Graphics engine main file
 *
 * @author	Achille Peternier (C) SUPSI [achille.peternier@supsi.ch] << change this to your group members
 */



//////////////
// #INCLUDE //
//////////////

   // Main include:
   #include "engine.h"
   
   // C/C++:
   #include <iostream>   
   #include <source_location>


#include <GL/freeglut.h>

//da valutare se lasciare qua


// Context params:
int windowId;

glm::mat4 perspective;
glm::mat4 ortho;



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

   //display cb from client
   void (*displayCallback)();

   Eng::Camera* activeCamera;

   std::unique_ptr<Eng::List> sceneList;

   /**
    * Constructor.
    */
   Reserved() : initFlag{ false } , activeCamera{ nullptr }
   {
       sceneList = std::make_unique<Eng::List>("Scene");
   }
};

//funzione usata solo per debug per vedere gli assi
void renderAxes()
{
    glDisable(GL_LIGHTING); // Disabilita le luci per avere colori puri
    glLineWidth(2.0f);      // Linee un po' più spesse

    glBegin(GL_LINES);
    // Asse X - ROSSO
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(100.0f, 0.0f, 0.0f); // Lunghezza 100

    // Asse Y - VERDE
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 100.0f, 0.0f);

    // Asse Z - BLU
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 100.0f);
    glEnd();

    glEnable(GL_LIGHTING); // Riabilita le luci se le usi
}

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


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Set a display callback from the client environment
 * @return void
 */
void ENG_API Eng::Base::setDisplayCallback(void (*callback)())
{
    reserved->displayCallback = callback;
}

//funzione per verificare che la cam si sposti e le luci funzionino correttamente

//funzione muletto per craere il comportamento dei componenti
void bababui()
{

    Eng::Base& eng = Eng::Base::getInstance();
    Eng::Camera* cam = eng.engGetActiveCamera();

    cam->apply();

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // Disegna gli assi all'origine (0,0,0) del mondo
    renderAxes();

    glutSolidTorus(5, 10, 10, 10);


    glutSwapBuffers();
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Init internal components. 
 * @return TF
 */
bool ENG_API Eng::Base::init(int argc, char* argv[])
{
   // Already initialized?
   if (reserved->initFlag)
   {
      std::cout << "ERROR: engine already initialized" << std::endl;
      return false;
   }
   //TEST
   
   basicFreeglutInitialization(argc, argv);
   
   glutReshapeFunc(Eng::Base::engReshapeCallback);
   glutDisplayFunc(bababui); //--------
   ///TEST

   // Done:
   std::cout << "[>] " << LIB_NAME << " initialized" << std::endl;
   reserved->initFlag = true;
   return true;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Run method that start the freeglutmainloop method
 * @return TF
 */
void ENG_API Eng::Base::run()
{
     glutMainLoop();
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

   // Done:
   std::cout << "[<] " << LIB_NAME << " deinitialized" << std::endl;
   reserved->initFlag = false;
   return true;
}

void ENG_API Eng::Base::basicFreeglutInitialization(int argc, char* argv[]) {
    // Here you can initialize most of the graphics engine's dependencies and default settings...
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowPosition(100, 100);

    glutInit(&argc, argv);

    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    windowId = glutCreateWindow("PROGETTO GRAFICA");

    // Global OpenGL settings:
    glEnable(GL_DEPTH_TEST);
    //glEnable(GL_LIGHTING);
}


/////////////////////
// OPENGL WRAPPERS //
/////////////////////

void ENG_API Eng::Base::engSetWindowName(char* name) {
    if (reserved->initFlag)
    {
        windowId = glutCreateWindow(name);
    }
}

void ENG_API Eng::Base::engSetColor(float r, float g, float b, float z) {
    if (reserved->initFlag)
    {
        glClearColor(r, g, b, z);
    }
}

void ENG_API Eng::Base::engSwapBuffers() {
    if (reserved->initFlag)
    {
        glutSwapBuffers();
    }
}

void ENG_API Eng::Base::engSwitchLight(unsigned int nr, bool lightOn) {
    if (reserved->initFlag)
    {
        lightOn ? glEnable(nr) : glDisable(nr);
    }
}

void ENG_API Eng::Base::engReshapeCallback(int width, int height)
{
    glViewport(0, 0, width, height);

    // 1. Gestione variabili globali (Legacy/Fallback)
    // Utile se non hai settato nessuna camera tramite setCamera
    if (height != 0) { // Prevenzione divisione per zero
        perspective = glm::perspective(glm::radians(90.0f), (float)width / (float)height, 1.0f, 100.0f);
        ortho = glm::ortho(0.0f, (float)width, 0.0f, (float)height, -1.0f, 1.0f);
    }

    // 2. Gestione CAMERA ATTIVA (Engine moderno)
    // Accediamo all'istanza singleton per arrivare a reserved
    Eng::Base& instance = getInstance();
    if (instance.reserved->activeCamera != nullptr)
    {
        // Aggiorniamo width e height della camera così ricalcola la matrice corretta
        instance.reserved->activeCamera->setWidth((float)width);
        instance.reserved->activeCamera->setHeight((float)height);
    }
}

void ENG_API Eng::Base::engAddToSceneList(Eng::Node* obj, glm::mat4 m)
{
    reserved->sceneList.get()->pass(obj, m);
}

void ENG_API Eng::Base::engSetCamera(Eng::Camera* camera) {
    reserved->activeCamera = camera;
}

Eng::Camera* Eng::Base::engGetActiveCamera()
{
    return reserved->activeCamera;
}