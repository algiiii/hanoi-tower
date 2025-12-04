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

void addTri(std::vector<Eng::Mesh::Vertex>& vertices, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, glm::vec3 normal)
{
    vertices.push_back({ p1, normal });
    vertices.push_back({ p2, normal });
    vertices.push_back({ p3, normal });
}

// 1. PIRAMIDE (Base quadrata)
Eng::Mesh* createPyramid(std::string name)
{
    Eng::Mesh* mesh = new Eng::Mesh(name, nullptr, glm::mat4(1.0f));
    std::vector<Eng::Mesh::Vertex> data;

    float s = 5.0f; // Semilato base

    // Vertici
    glm::vec3 apex(0.0f, s, 0.0f);   // Punta in alto
    glm::vec3 fl(-s, -s, s); // Front-Left
    glm::vec3 fr(s, -s, s); // Front-Right
    glm::vec3 br(s, -s, -s); // Back-Right
    glm::vec3 bl(-s, -s, -s); // Back-Left

    // Base (2 triangoli che fanno un quadrato, normale GIÙ)
    addQuad(data, bl, br, fr, fl, glm::vec3(0, -1, 0));

    // Facce laterali (Triangoli)
    // Fronte (Normale approssimata inclinata in avanti)
    addTri(data, fl, fr, apex, glm::normalize(glm::vec3(0, 1, 1)));
    // Destra
    addTri(data, fr, br, apex, glm::normalize(glm::vec3(1, 1, 0)));
    // Retro
    addTri(data, br, bl, apex, glm::normalize(glm::vec3(0, 1, -1)));
    // Sinistra
    addTri(data, bl, fl, apex, glm::normalize(glm::vec3(-1, 1, 0)));

    mesh->setVertices(data);
    return mesh;
}

// 3. DIAMANTE (Ottaedro - due piramidi unite)
Eng::Mesh* createDiamond(std::string name)
{
    Eng::Mesh* mesh = new Eng::Mesh(name, nullptr, glm::mat4(1.0f));
    std::vector<Eng::Mesh::Vertex> data;

    float s = 5.0f;

    // Vertici sugli assi
    glm::vec3 top(0, s, 0);
    glm::vec3 bot(0, -s, 0);
    glm::vec3 front(0, 0, s);
    glm::vec3 right(s, 0, 0);
    glm::vec3 back(0, 0, -s);
    glm::vec3 left(-s, 0, 0);

    // Piramide sopra
    addTri(data, left, front, top, glm::normalize(glm::vec3(-1, 1, 1)));
    addTri(data, front, right, top, glm::normalize(glm::vec3(1, 1, 1)));
    addTri(data, right, back, top, glm::normalize(glm::vec3(1, 1, -1)));
    addTri(data, back, left, top, glm::normalize(glm::vec3(-1, 1, -1)));

    // Piramide sotto
    addTri(data, front, left, bot, glm::normalize(glm::vec3(-1, -1, 1)));
    addTri(data, right, front, bot, glm::normalize(glm::vec3(1, -1, 1)));
    addTri(data, back, right, bot, glm::normalize(glm::vec3(1, -1, -1)));
    addTri(data, left, back, bot, glm::normalize(glm::vec3(-1, -1, -1)));

    mesh->setVertices(data);
    return mesh;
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

// 4. PIANO TASSELLATO (Per vedere bene le luci)
Eng::Mesh* createPlane(std::string name)
{
    Eng::Mesh* mesh = new Eng::Mesh(name, nullptr, glm::mat4(1.0f));
    std::vector<Eng::Mesh::Vertex> data;

    float size = 200.0f;        // Dimensione totale del piano
    int subdivisions = 64;      // Numero di quadratini per lato (più alto = luce più precisa)
    float step = size / subdivisions;
    float start = -size / 2.0f; // Iniziamo da -100

    // Normale sempre verso l'alto
    glm::vec3 normal(0.0f, 1.0f, 0.0f);

    for (int x = 0; x < subdivisions; ++x)
    {
        for (int z = 0; z < subdivisions; ++z)
        {
            // Calcoliamo le coordinate dei 4 angoli del quadratino corrente
            float x0 = start + x * step;
            float z0 = start + z * step;
            float x1 = x0 + step;
            float z1 = z0 + step;

            // Creiamo i 4 vertici
            // p0: Basso-Sx, p1: Basso-Dx, p2: Alto-Dx, p3: Alto-Sx
            // Nota: L'ordine dipende da come è fatto il tuo addQuad.
            // Assumiamo che funzioni in senso antiorario o standard.
            glm::vec3 p0(x0, 0.0f, z0);
            glm::vec3 p1(x1, 0.0f, z0);
            glm::vec3 p2(x1, 0.0f, z1);
            glm::vec3 p3(x0, 0.0f, z1);

            // Aggiungiamo il quadratino alla mesh
            addQuad(data, p0, p1, p2, p3, normal);
        }
    }

    mesh->setVertices(data);
    return mesh;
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

    glm::vec3 camPos    = glm::vec3(10.0f, 10.0f, 10.0f);
    glm::vec3 camTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 camUp     = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 cameraMatrix = glm::inverse(glm::lookAt(camPos, camTarget, camUp));

    //creiamo la camera a la impostiamo come attiva
    Eng::Perspective* myCam = new Eng::Perspective("MainCam", nullptr, cameraMatrix, 0.1f, 1000.0f, 800, 600, 90.0f);

    eng.engSetCamera(myCam);

    //Eng::Omni* omniLight = new Eng::Omni("OmniLight", nullptr, glm::mat4(1.0f), 1, glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f));

    //eng.engAddToSceneList(omniLight, glm::mat4(1.0));

    //aggiungiamo un cubo fatto da noi
    // 1. CUBO (Al Centro)
    Eng::Mesh* myCube = createCube("CuboCentral");
    glm::mat4 matCube = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 10.0f, 0.0f));
    eng.engAddToSceneList(myCube, matCube); // Posizione (0,0,0)

    // 2. PIRAMIDE (Spostata sull'asse X positivo -> Destra)
    Eng::Mesh* myPyramid = createPyramid("PiramideDx");
    glm::mat4 matPyramid = glm::translate(glm::mat4(1.0f), glm::vec3(15.0f, 10.0f, 0.0f));
    eng.engAddToSceneList(myPyramid, matPyramid);

    // 3. DIAMANTE (Spostato sull'asse Z positivo -> Davanti)
    Eng::Mesh* myDiamond = createDiamond("DiamanteFront");
    glm::mat4 matDiamond = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 10.0f, 15.0f));
    eng.engAddToSceneList(myDiamond, matDiamond);

    Eng::Mesh* plane = createPlane("BasicPlane");
    glm::mat4 matPlane = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
    eng.engAddToSceneList(plane, matPlane);

    //test Omni Light
    Eng::Omni* omniLight = new Eng::Omni("OmniLight", nullptr, glm::mat4(1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f));
    glm::mat4 matOmni = glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, 10.0f, -30.0f));
    //eng.engAddToSceneList(omniLight, matOmni);

    Eng::Spot* spotLight = new Eng::Spot("SpotLight", nullptr, glm::mat4(1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), 45.0f, glm::vec3(0.0f, -1.0f, 0.0f));
    glm::mat4 matSpot = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 30.0f, 0.0f));
    //eng.engAddToSceneList(spotLight, matSpot);

    Eng::Directional* directionalLight = new Eng::Directional("DirectionalLight", nullptr, glm::mat4(1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f));
    glm::mat4 matDirectional = glm::rotate(glm::mat4(1.0f), glm::radians(-45.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    eng.engAddToSceneList(directionalLight, matDirectional);

    eng.run();

   // Release engine:
   eng.free();

   free(myCube);
   free(myPyramid);
   free(myDiamond);
   free(plane);
   free(omniLight);
   free(spotLight);
   free(directionalLight);

   // Done:
   std::cout << "\n[application terminated]" << std::endl;
   return 0;
}
