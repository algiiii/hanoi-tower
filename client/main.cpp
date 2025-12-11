/**
 * @file		main.cpp
 * @brief	Client application (that uses the graphics engine)
 */

#include "engine.h"
#include <iostream>
#include <vector>

 // FPS Counter variables
int frameCount = 0;
int currentTime = 0;
int previousTime = 0;
float fps = 0.0f;

// Context params:
int windowId;

void keyboardCallback(int key)
{
    Eng::Base& eng = Eng::Base::getInstance();
    Eng::Camera* cam = eng.engGetActiveCamera();
    if (cam == nullptr) return;

    switch (key) {
    case 'w':
        eng.moveNodeDelta(cam, glm::vec3(0.0f, 0.0f, 10.0f));
        break;
    case 's':
        eng.moveNodeDelta(cam, glm::vec3(0.0f, 0.0f, -10.0f));
        break;
    case 'a':
        eng.moveNodeDelta(cam, glm::vec3(10.0f, 0.0f, 0.0f));
        break;
    case 'd':
        eng.moveNodeDelta(cam, glm::vec3(-10.0f, 0.0f, 0.0f));
        break;
    }
}

// Callback per tasti speciali (Freccette)
void specialCallback(Eng::SpecialKey key)
{
    Eng::Camera* cam = Eng::Base::getInstance().engGetActiveCamera();
    if (cam == nullptr) return;

    glm::mat4 mat = cam->getMatrix();
    float speed = 2.0f;

    switch (key) {
    case Eng::SpecialKey::LEFT:
        mat = glm::rotate(mat, glm::radians(speed), glm::vec3(0, 1, 0));
        break;
    case Eng::SpecialKey::RIGHT:
        mat = glm::rotate(mat, glm::radians(-speed), glm::vec3(0, 1, 0));
        break;
    case Eng::SpecialKey::UP:
        mat = glm::rotate(mat, glm::radians(speed), glm::vec3(1, 0, 0));
        break;
    case Eng::SpecialKey::DOWN:
        mat = glm::rotate(mat, glm::radians(-speed), glm::vec3(1, 0, 0));
        break;
    }

    cam->setMatrix(mat);
}

 //funzione muletto per testare il comportamento dei componenti
void bababui()
{

    Eng::Base& eng = Eng::Base::getInstance();

    Eng::Camera* cam = eng.engGetActiveCamera();
    Eng::Node* root = eng.getSceneRoot(); // Recuperiamo la radice

    eng.getSceneList()->emptyList();

    if (root != nullptr) {
        // Passiamo la radice con una matrice identità iniziale
        eng.getSceneList()->pass(root, glm::mat4(1.0f));
    }

    glm::mat4 viewMatrix = glm::mat4(1.0f); // Fallback se non c'è camera
    if (cam != nullptr) {
        cam->apply(); // Carica la Proiezione e la Vista

        // Salviamo la View Matrix per passarla alla scena!
        viewMatrix = glm::inverse(cam->getWorldCoordinates());
    }

    if (root != nullptr) {
        //!!!!!!!!!SOLTANTO UNA CHIAMATA ALLA ROOT!!!!!!!!
        eng.engRenderScene(viewMatrix);
    }

    eng.endFrame(windowId);
}


// --- MAIN ---
int main(int argc, char* argv[])
{
    std::cout << "Client application example" << std::endl;

    // Init engine:
    Eng::Base& eng = Eng::Base::getInstance();
    if (!eng.init(argc, argv, "Progetto Grafica")) {
        std::cout << "Failed initialization, exiting" << std::endl;
        return -1;
    }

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

    eng.setDisplayCallback(bababui);
    eng.setSpecialKeyCallback(specialCallback);
    eng.setKeyboardCallback(keyboardCallback);

    eng.toggleShowFrames();

    eng.run();

    eng.free();

    // PULIZIA CORRETTA (Basta cancellare la root e la camera)
    delete myCam;
    delete myCam2;
    
    std::cout << "\n[application terminated]" << std::endl;
    return 0;
}