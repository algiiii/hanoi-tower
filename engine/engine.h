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
    // Nota: Non passiamo x, y del mouse perch� spesso nei giochi tastiera e mouse sono gestiti separatamente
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
        // --- CODICE CORRETTO ---
        Base(Base const&) = delete;
        void operator=(Base const&) = delete;
        ENG_API ~Base();


        // Singleton:
        ENG_API static Base& getInstance();

        // Init/free:
        ENG_API bool init(int argc, char* argv[], const char* windowName);
        ENG_API bool free();

        /**
         * @brief Sets the display callback function.
         * @param callback The function to be called when the screen needs to be redrawn.
         */
        ENG_API void setDisplayCallback(void (*callback)());

        /**
         * @brief Sets the keyboard callback function.
         * @param callback The function to be called when a key is pressed.
         */
        ENG_API void setKeyboardCallback(void (*callback)(int key));

        /**
         * @brief Starts the engine's main loop.
         */
        ENG_API void run();

        /////////////////////
        // OPENGL WRAPPERS //
        /////////////////////

        /**
         * @brief Switches a light on or off.
         * @param nr The index of the light to switch.
         * @param lightOn True to turn the light on, false to turn it off.
         */
        ENG_API  void engSwitchLight(unsigned int nr, bool lightOn);

        /**
         * @brief Adds a node to the scene graph.
         * @param obj The node to add.
         * @param m The transformation matrix of the node.
         */
        ENG_API void engAddToSceneList(Eng::Node* obj, glm::mat4 m);

        /**
         * @brief Adds a camera to the scene.
         * @param camera The camera to add.
         */
        ENG_API void engAddCamera(Eng::Camera* camera);

        /**
         * @brief Gets the currently active camera.
         * @return A pointer to the active camera.
         */
        ENG_API Eng::Camera* engGetActiveCamera();

        /**
         * @brief Toggles between the available cameras.
         */
        ENG_API void toggleActiveCamera();

        /**
         * @brief Renders the scene.
         * @param C The transformation matrix to apply to the scene.
         */
        ENG_API void engRenderScene(const glm::mat4& C) const;

        //root management
        /**
         * @brief Sets the root node of the scene.
         * @param root The node to be set as the root.
         */
        ENG_API void setSceneRoot(Eng::Node* root);

        /**
         * @brief Gets the root node of the scene.
         * @return A pointer to the root node.
         */
        ENG_API Eng::Node* getSceneRoot();

        /**
         * @brief Gets the list of nodes in the scene.
         * @return A pointer to the list of nodes.
         */
        ENG_API Eng::List* getSceneList();

        /**
         * @brief Loads a scene from an OVO file.
         * @param path The path to the OVO file.
         */
        ENG_API void engLoadSceneFromOVO(std::string path);

        //useful methods to allow manipulate the scene
        /**
         * @brief Moves a node to a new position.
         * @param node The node to move.
         * @param newPosition The new position of the node.
         */
        ENG_API void moveNodeTo(Eng::Node* node, glm::vec3 newPosition);

        /**
         * @brief Moves a node by a certain amount.
         * @param node The node to move.
         * @param delta The amount to move the node by.
         */
        ENG_API void moveNodeDelta(Eng::Node* node, glm::vec3 delta);

        /**
         * @brief Rotates a node.
         * @param node The node to rotate.
         * @param degrees The number of degrees to rotate the node by.
         * @param direction The axis to rotate the node around.
         */
        ENG_API void rotateNode(Eng::Node* node, float degrees, glm::vec3 direction);
;

        //DA FARE USARE AL CLIENT
        /**
         * @brief Sets the special key callback function.
         * @param callback The function to be called when a special key is pressed.
         */
        ENG_API void setSpecialKeyCallback(InputCallback callback);

        //methods to wrap functions that should be in the display callback (but cant)
        /**
         * @brief Ends the current frame and swaps the buffers.
         * @param windowId The ID of the window to end the frame for.
         */
        ENG_API void endFrame(int windowId);

        /**
         * @brief Toggles the display of the frame rate.
         */
        ENG_API void toggleShowFrames();

        /**
         * @brief Renders a label on the screen.
         * @param corner The corner of the screen to render the label in.
         * @param text The text of the label.
         * @param padding The padding to apply to the label.
         */
        ENG_API void renderLabel(Eng::Corners corner, const std::string& text, float padding);

        /**
         * @brief Renders the shadows.
         * @param viewMatrix The view matrix of the camera.
         * @param groundNode The node to cast the shadows on.
         * @param offset The offset to apply to the shadows.
         */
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

