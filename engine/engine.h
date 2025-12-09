/**
 * @file		engine.h
 * @brief	Graphics engine main include file
 *
 * @author	Achille Peternier (C) SUPSI [achille.peternier@supsi.ch] << change this to your group members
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

///////////////////////
// MAIN ENGINE CLASS //
///////////////////////

/**
 * @brief Base engine main class. This class is a singleton.
 */
    class ENG_API Base final
    {
        //////////
    public: //
        //////////	      

           // Const/dest:
        Base(Base const&) = delete;
        ~Base();

        // Operators:
        void operator=(Base const&) = delete;

        // Singleton:
        static Base& getInstance();

        // Init/free:
        bool init(int argc, char* argv[]);
        bool free();

        void setDisplayCallback(void (*callback)());

        void run();

        /////////////////////
        // OPENGL WRAPPERS //
        /////////////////////

        void engSetWindowName(char* name);

        void engSetColor(float r, float g, float b, float z);

        void engSwapBuffers();

        void engSwitchLight(unsigned int nr, bool lightOn);

        void engAddToSceneList(Eng::Node* obj, glm::mat4 m);

        void engSetCamera(Eng::Camera* camera);

        Eng::Camera* engGetActiveCamera();

        Eng::Node* engGetFirstLight();

        void engRenderScene(const glm::mat4& C) const;

        //move a specific object
        void setControlledNode(Eng::Node* node);

        Eng::Node* getControlledNode();

        //root management
        void setSceneRoot(Eng::Node* root);

        Eng::Node* getSceneRoot();

        Eng::List* getSceneList();

       void engLoadSceneFromOVO(std::string path);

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

        void basicFreeglutInitialization(int argc, char* argv[]);

        static void engDisplayCallback();

    };

}; // end of namespace Eng::

