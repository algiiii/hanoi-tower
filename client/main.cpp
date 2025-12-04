/**
 * @file		main.cpp
 * @brief	Client application (that uses the graphics engine)
 *
 * @author	Achille Peternier (C) SUPSI [achille.peternier@supsi.ch] << change this to your group members
 */



//////////////
// #INCLUDE //
//////////////

   // Library header:
   #include "engine.h"

   // C/C++:
   #include <iostream>

/**
 * Custom display callback
 */



//////////
// MAIN //
//////////

#include <vector>

// Helper per aggiungere un quadrato (2 triangoli) alla lista
void addQuad(std::vector<Eng::Mesh::Vertex>& vertices,
    glm::vec3 bl, glm::vec3 br, glm::vec3 tr, glm::vec3 tl, // Bottom-Left, Bottom-Right, Top-Right, Top-Left
    glm::vec3 normal)
{
    // Primo triangolo
    vertices.push_back({ bl, normal });
    vertices.push_back({ br, normal });
    vertices.push_back({ tr, normal });

    // Secondo triangolo
    vertices.push_back({ bl, normal });
    vertices.push_back({ tr, normal });
    vertices.push_back({ tl, normal });
}

Eng::Mesh* createCube(std::string name)
{
    Eng::Mesh* cube = new Eng::Mesh(name, nullptr, glm::mat4(1.0f));
    std::vector<Eng::Mesh::Vertex> data;

    float s = 5.0f; // Metà lato (Lato totale = 10)

    // Definiamo gli 8 angoli
    glm::vec3 p0(-s, -s, s); // Fronte Basso Sx
    glm::vec3 p1(s, -s, s); // Fronte Basso Dx
    glm::vec3 p2(s, s, s); // Fronte Alto Dx
    glm::vec3 p3(-s, s, s); // Fronte Alto Sx
    glm::vec3 p4(-s, -s, -s); // Retro Basso Sx
    glm::vec3 p5(s, -s, -s); // Retro Basso Dx
    glm::vec3 p6(s, s, -s); // Retro Alto Dx
    glm::vec3 p7(-s, s, -s); // Retro Alto Sx

    // Fronte (Z+)
    addQuad(data, p0, p1, p2, p3, glm::vec3(0, 0, 1));
    // Retro (Z-)
    addQuad(data, p5, p4, p7, p6, glm::vec3(0, 0, -1));
    // Sinistra (X-)
    addQuad(data, p4, p0, p3, p7, glm::vec3(-1, 0, 0));
    // Destra (X+)
    addQuad(data, p1, p5, p6, p2, glm::vec3(1, 0, 0));
    // Sopra (Y+)
    addQuad(data, p3, p2, p6, p7, glm::vec3(0, 1, 0));
    // Sotto (Y-)
    addQuad(data, p4, p5, p1, p0, glm::vec3(0, -1, 0));

    cube->setVertices(data);
    return cube;
}


/**
 * Application entry point.
 * @param argc number of command-line arguments passed
 * @param argv array containing up to argc passed arguments
 * @return error code (0 on success, error code otherwise)
 */
int main(int argc, char *argv[])
{
   // Credits:
   std::cout << "Client application example, A. Peternier (C) SUPSI" << std::endl;
   std::cout << std::endl;

   // Init engine:
   Eng::Base &eng = Eng::Base::getInstance();

   eng.init(argc, argv);

   std::vector<Eng::Mesh::Vertex> dati;

    glm::vec3 camPos    = glm::vec3(30.0f, 10.0f, 10.0f);
    glm::vec3 camTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 camUp     = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 cameraMatrix = glm::inverse(glm::lookAt(camPos, camTarget, camUp));

    //creiamo la camera a la impostiamo come attiva
    Eng::Perspective* myCam = new Eng::Perspective("MainCam", nullptr, cameraMatrix, 0.1f, 1000.0f, 800, 600, 90.0f);

    eng.engSetCamera(myCam);

    //Eng::Omni* omniLight = new Eng::Omni("OmniLight", nullptr, glm::mat4(1.0f), 1, glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f));

    //eng.engAddToSceneList(omniLight, glm::mat4(1.0));

    //aggiungiamo un cubo fatto da noi
    Eng::Mesh* myCube = createCube("CuboTest");

    eng.engAddToSceneList(myCube, glm::mat4(1.0f));

    eng.run();

   // Release engine:
   eng.free();

   // Done:
   std::cout << "\n[application terminated]" << std::endl;
   return 0;
}
