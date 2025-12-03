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

//da valutare se lasciare qua
#include "Object.h"
#include "Node.h"
#include "Mesh.h"
#include "Material.h"
#include "Texture.h"
#include "Light.h"
#include "Omni.h"
#include "Spot.h"
#include "Directional.h"
#include "Camera.h"
#include "Perspective.h"
#include "Orthographic.h"
#include "List.h"

// Context params:
int windowId;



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

   /**
    * Constructor.
    */
   Reserved() : initFlag{ false } 
   {}
};


void bababui()
{
    glClearColor(0.5f, 0.6f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_DEPTH_TEST);

    // Set a matrix to move our triangle: 
    glm::mat4 translation = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -45.0f));

    // Compute model matrix:
    glm::mat4 f = translation;

    // Set model matrix as current OpenGL matrix:
    glLoadMatrixf(glm::value_ptr(f));

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glutSolidCube(10);

    glutSwapBuffers();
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

   // Here you can initialize most of the graphics engine's dependencies and default settings...
   glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
   glutInitWindowPosition(100, 100);

   glutInit(&argc, argv);

   glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

   windowId = glutCreateWindow("PROGETTO GRAFICA");

   // Global OpenGL settings:
   glEnable(GL_DEPTH_TEST);
   glEnable(GL_LIGHTING);
   
   glutDisplayFunc(bababui);
   
   // Done:
   std::cout << "[>] " << LIB_NAME << " initialized" << std::endl;
   reserved->initFlag = true;
   return true;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * RUn method that start the freeglutmainloop method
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


