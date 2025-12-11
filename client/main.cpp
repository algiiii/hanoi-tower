/**
 * @file		main.cpp
 * @brief	Client application (that uses the graphics engine)
 */

#include "engine.h"
#include <iostream>
#include <vector>

// --- MAIN ---
int main(int argc, char* argv[])
{
    std::cout << "Client application example" << std::endl;

    // Init engine:
    Eng::Base& eng = Eng::Base::getInstance();
    eng.init(argc, argv);

    //carimanto da ovo
    
    eng.engLoadSceneFromOVO("..\\model\\GraphicsProject.ovo");

    glm::vec3 camPos = glm::vec3(0.0f, 50.0f, -120.0f);
    glm::vec3 camTarget = glm::vec3(0.0f, 20.0f, 0.0f);
    glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 cameraMatrix = glm::inverse(glm::lookAt(camPos, camTarget, camUp));
    Eng::Perspective* myCam = new Eng::Perspective("MainCam", nullptr, cameraMatrix, 0.1f, 1000.0f, 800, 600, 45.0f);
    eng.engAddCamera(myCam);

    glm::vec3 camPos2 = glm::vec3(-80.0f, 50.0f, -120.0f);
    glm::vec3 camTarget2 = glm::vec3(0.0f, 20.0f, 0.0f);
    glm::vec3 camUp2 = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 cameraMatrix2 = glm::inverse(glm::lookAt(camPos2, camTarget2, camUp2));
    Eng::Perspective* myCam2 = new Eng::Perspective("SecondaryCam", nullptr, cameraMatrix2, 0.1f, 1000.0f, 800, 600, 45.0f);
    eng.engAddCamera(myCam2);

    //eng.setControlledNode

    eng.run();

    eng.free();

    // PULIZIA CORRETTA (Basta cancellare la root e la camera)
    delete myCam;
    delete myCam2;
    
    std::cout << "\n[application terminated]" << std::endl;
    return 0;
}