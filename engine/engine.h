/**
 * @file		engine.h
 * @brief	Graphics engine main include file
 *
 * @author	Algisi Gabriele - Figatti Lorenzo - Mondini Manuela
 */
#pragma once



 //////////////
 // #INCLUDE //
 //////////////

   // C/C++:         
#include <memory> 
#include <string>
#include <vector>
#include <stdio.h>
#include <iostream>
#include <fstream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//for ovoreader
#include <map>
#include <glm/gtc/packing.hpp>


/////////////
// VERSION //
/////////////

   // Generic info:
#ifdef _DEBUG
#define LIB_NAME      "My Graphics Engine v0.1a (debug)"   ///< Library credits
#else
#define LIB_NAME      "My Graphics Engine v0.1a"   ///< Library credits
#endif
#define LIB_VERSION   10                           ///< Library version (divide by 10)

// Export API:
#ifdef _WINDOWS
   // Specifies i/o linkage (VC++ spec):
#ifdef ENGINE_EXPORTS
#define ENG_API __declspec(dllexport)
#else
#define ENG_API __declspec(dllimport)
#endif      

// Get rid of annoying warnings:
#pragma warning(disable : 4251) 
#else // Under linux
#define ENG_API
#endif





///////////////
// NAMESPACE //
///////////////

namespace Eng {



    //////////////
    // #INCLUDE //
    //////////////   

       // You can subinclude here other headers of your engine...


    #include "Object.h"
    #include "Node.h"
    #include "Texture.h"
    #include "Material.h"
    #include "Mesh.h"
    #include "Light.h"
    #include "Omni.h"
    #include "Spot.h"
    #include "Directional.h"
    #include "Camera.h"
    #include "Perspective.h"
    #include "Orthographic.h"
    #include "List.h"
    #include "Ovoreader.h"

    // 1. Tasti Speciali mappati dall'Engine
    enum class SpecialKey {
        UP, DOWN, LEFT, RIGHT, UNKNOWN
    };

    enum class Corners {
        TOP_RIGHT, TOP_LEFT, BOTTOM_RIGHT, BOTTOM_LEFT
    };

    // 2. Definizione della callback "pulita" per il client
    // Nota: Non passiamo x, y del mouse perché spesso nei giochi tastiera e mouse sono gestiti separatamente
    typedef void (*InputCallback)(SpecialKey key);


///////////////////////
// MAIN ENGINE CLASS //
///////////////////////

/**
 * @brief Base engine main class. This class is a singleton.
 */
    class Base final
    {
        //////////
    public: //
        //////////	      

           // Const/dest:
        ENG_API Base(Base const&) = delete;
        ENG_API ~Base();

        // Operators:
        ENG_API void operator=(Base const&) = delete;

        // Singleton:
        ENG_API static Base& getInstance();

        // Init/free:
        ENG_API bool init(int argc, char* argv[], const char* windowName);
        ENG_API bool free();

        ENG_API void setDisplayCallback(void (*callback)());

        ENG_API void setKeyboardCallback(void (*callback)(int key));

        ENG_API void run();

        /////////////////////
        // OPENGL WRAPPERS //
        /////////////////////

        ENG_API  void engSwitchLight(unsigned int nr, bool lightOn);

        ENG_API void engAddToSceneList(Eng::Node* obj, glm::mat4 m);

        ENG_API void engAddCamera(Eng::Camera* camera);

        ENG_API Eng::Camera* engGetActiveCamera();

        ENG_API void toggleActiveCamera();

        ENG_API void engRenderScene(const glm::mat4& C) const;

        //root management
        ENG_API void setSceneRoot(Eng::Node* root);

        ENG_API Eng::Node* getSceneRoot();

        ENG_API Eng::List* getSceneList();

        ENG_API void engLoadSceneFromOVO(std::string path);

        //useful methods to allow manipulate the scene
        ENG_API void moveNodeTo(Eng::Node* node, glm::vec3 newPosition);

        ENG_API void moveNodeDelta(Eng::Node* node, glm::vec3 delta);

        ENG_API void rotateNode(Eng::Node* node, float degrees, glm::vec3 direction);
;

        //DA FARE USARE AL CLIENT
        ENG_API void setSpecialKeyCallback(InputCallback callback);

        //methods to wrap functions that should be in the display callback (but cant)
        ENG_API void endFrame(int windowId);

        ENG_API void toggleShowFrames();

        ENG_API void renderLabel(Eng::Corners corner, const std::string& text, float padding);

        ENG_API void engRenderShadows(const glm::mat4& viewMatrix, Eng::Mesh* groundNode, float offset);

    ///////////
    private: //
        ///////////	

           // Reserved:
        struct Reserved;
        std::unique_ptr<Reserved> reserved;

       bool shadowsEnabled = false;

       // Const/dest:
       Base();

        static void engReshapeCallback(int width, int heights);

        void basicFreeglutInitialization(int argc, char* argv[], const char* windowName);

        static void engDisplayCallback();

        void internalRenderLoop();

        void renderText(float x, float z, const std::string& text);


    };

}; // end of namespace Eng::

