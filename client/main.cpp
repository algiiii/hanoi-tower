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

    // --- CONFIGURAZIONE CAMERA ---

    // 1. Definiamo la posizione della camera (Eye)
    //    X=4 (destra), Y=3 (alto), Z=5 (indietro) -> Vista angolata
    glm::vec3 camPos    = glm::vec3(30.0f, 10.0f, 10.0f);

    // 2. Definiamo il punto da guardare (Center) -> L'origine degli assi
    glm::vec3 camTarget = glm::vec3(0.0f, 0.0f, 0.0f);

    // 3. Definiamo il vettore "alto" (Up) -> L'asse Y
    glm::vec3 camUp     = glm::vec3(0.0f, 1.0f, 0.0f);

    // 4. Calcoliamo la matrice
    //    glm::lookAt restituisce la View Matrix (che serve per il rendering).
    //    Tuttavia, quando creiamo un NODO camera (Eng::Perspective), l'engine si aspetta
    //    la "Posizione nel mondo" dell'oggetto camera. Quindi dobbiamo INVERTIRE la lookAt.
    glm::mat4 cameraMatrix = glm::inverse(glm::lookAt(camPos, camTarget, camUp));


    // Creiamo la camera con la matrice calcolata
    Eng::Perspective* myCam = new Eng::Perspective("MainCam", nullptr, cameraMatrix, 0.1f, 1000.0f, 800, 600, 90.0f);

    eng.engSetCamera(myCam);

    eng.run();

   // Release engine:
   eng.free();

   // Done:
   std::cout << "\n[application terminated]" << std::endl;
   return 0;
}
