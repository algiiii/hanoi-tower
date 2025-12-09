/**
 * @file		main.cpp
 * @brief	Client application (that uses the graphics engine)
 */

#include "engine.h"
#include <iostream>
#include <vector>

 // --- FUNZIONI HELPER ---
void addQuad(std::vector<Eng::Mesh::Vertex>& vertices, glm::vec3 bl, glm::vec3 br, glm::vec3 tr, glm::vec3 tl, glm::vec3 normal) {
    vertices.push_back({ bl, normal });
    vertices.push_back({ br, normal });
    vertices.push_back({ tr, normal });
    vertices.push_back({ bl, normal });
    vertices.push_back({ tr, normal });
    vertices.push_back({ tl, normal });
}

void addTri(std::vector<Eng::Mesh::Vertex>& vertices, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, glm::vec3 normal) {
    vertices.push_back({ p1, normal });
    vertices.push_back({ p2, normal });
    vertices.push_back({ p3, normal });
}

Eng::Mesh* createPyramid(std::string name, glm::mat4 matrix) {
    Eng::Mesh* mesh = new Eng::Mesh(name, nullptr, matrix);
    std::vector<Eng::Mesh::Vertex> data;
    float s = 5.0f;
    glm::vec3 apex(0.0f, s, 0.0f);
    glm::vec3 fl(-s, -s, s);
    glm::vec3 fr(s, -s, s);
    glm::vec3 br(s, -s, -s);
    glm::vec3 bl(-s, -s, -s);
    addQuad(data, bl, br, fr, fl, glm::vec3(0, -1, 0));
    addTri(data, fl, fr, apex, glm::normalize(glm::vec3(0, 1, 1)));
    addTri(data, fr, br, apex, glm::normalize(glm::vec3(1, 1, 0)));
    addTri(data, br, bl, apex, glm::normalize(glm::vec3(0, 1, -1)));
    addTri(data, bl, fl, apex, glm::normalize(glm::vec3(-1, 1, 0)));
    mesh->setVertices(data);
    return mesh;
}

Eng::Mesh* createCube(std::string name, glm::mat4 matrix) {
    Eng::Mesh* cube = new Eng::Mesh(name, nullptr, matrix);
    std::vector<Eng::Mesh::Vertex> data;
    float s = 5.0f;
    glm::vec3 p0(-s, -s, s); glm::vec3 p1(s, -s, s); glm::vec3 p2(s, s, s); glm::vec3 p3(-s, s, s);
    glm::vec3 p4(-s, -s, -s); glm::vec3 p5(s, -s, -s); glm::vec3 p6(s, s, -s); glm::vec3 p7(-s, s, -s);
    addQuad(data, p0, p1, p2, p3, glm::vec3(0, 0, 1));
    addQuad(data, p5, p4, p7, p6, glm::vec3(0, 0, -1));
    addQuad(data, p4, p0, p3, p7, glm::vec3(-1, 0, 0));
    addQuad(data, p1, p5, p6, p2, glm::vec3(1, 0, 0));
    addQuad(data, p3, p2, p6, p7, glm::vec3(0, 1, 0));
    addQuad(data, p4, p5, p1, p0, glm::vec3(0, -1, 0));
    cube->setVertices(data);
    return cube;
}

Eng::Mesh* createPlane(std::string name, Eng::Node* parent) {
    Eng::Mesh* mesh = new Eng::Mesh(name, parent, glm::mat4(1.0f));
    std::vector<Eng::Mesh::Vertex> data;
    float size = 200.0f;
    int subdivisions = 64;
    float step = size / subdivisions;
    float start = -size / 2.0f;
    glm::vec3 normal(0.0f, 1.0f, 0.0f);

    for (int x = 0; x < subdivisions; ++x) {
        for (int z = 0; z < subdivisions; ++z) {
            float x0 = start + x * step;
            float z0 = start + z * step;
            float x1 = x0 + step;
            float z1 = z0 + step;
            glm::vec3 p0(x0, 0.0f, z0);
            glm::vec3 p1(x1, 0.0f, z0);
            glm::vec3 p2(x1, 0.0f, z1);
            glm::vec3 p3(x0, 0.0f, z1);
            addQuad(data, p0, p1, p2, p3, normal);
        }
    }
    mesh->setVertices(data);
    return mesh;
}

// --- MAIN ---
int main(int argc, char* argv[])
{
    std::cout << "Client application example" << std::endl;

    // Init engine:
    Eng::Base& eng = Eng::Base::getInstance();
    eng.init(argc, argv);

    //carimanto da ovo
    
    eng.engLoadSceneFromOVO("C:\\Users\\Utente\\Documents\\Uni\\Grafica\\GraphicsProject.ovo");

    glm::vec3 camPos = glm::vec3(40.0f, 30.0f, 40.0f);
    glm::vec3 camTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 cameraMatrix = glm::inverse(glm::lookAt(camPos, camTarget, camUp));
    Eng::Perspective* myCam = new Eng::Perspective("MainCam", nullptr, cameraMatrix, 0.1f, 1000.0f, 800, 600, 60.0f);
    eng.engSetCamera(myCam);

    //eng.setControlledNode

    eng.run();

    eng.free();

    // PULIZIA CORRETTA (Basta cancellare la root e la camera)
    delete myCam;
    /*
    // 1. CAMERA
    glm::vec3 camPos = glm::vec3(30.0f, 30.0f, 30.0f); // Posizione ALTA per vedere bene
    glm::vec3 camTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 cameraMatrix = glm::inverse(glm::lookAt(camPos, camTarget, camUp));
    Eng::Perspective* myCam = new Eng::Perspective("MainCam", nullptr, cameraMatrix, 0.1f, 1000.0f, 800, 600, 60.0f);
    eng.engSetCamera(myCam);

    // 2. ROOT (Piano)
    Eng::Mesh* plane = createPlane("BasicPlane", nullptr);
    eng.setSceneRoot(plane); // Impostiamo la radice (TUTTO deve essere figlio di questo)

    // 3. OGGETTI (Figli del Piano)
    glm::mat4 matPyramid = glm::translate(glm::mat4(1.0f), glm::vec3(15.0f, 5.0f, 0.0f));
    Eng::Mesh* myPyramid = createPyramid("PiramideDx", matPyramid);
    plane->addChild(myPyramid); // <--- SOLO QUESTO SERVE. Niente engAddToSceneList

    glm::mat4 matCube = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 5.0f, 0.0f));
    Eng::Mesh* myCube = createCube("CuboCentral", matCube);
    plane->addChild(myCube);    // <--- Aggiunto alla gerarchia

    // 4. LUCI
    // Omni
    glm::mat4 matOmni = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 20.0f, 0.0f));
    Eng::Omni* omniLight = new Eng::Omni("OmniLight", plane, matOmni, glm::vec4(0.2f, 0.2f, 0.2f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
    plane->addChild(omniLight); // <--- Aggiunto alla gerarchia

    glm::mat4 matSpot = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 10.0f, 0.0f));
    Eng::Spot* spotLight = new Eng::Spot("SpotLight", plane, matSpot, glm::vec4(0.2f, 0.2f, 0.2f, 1.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f), glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 30, glm::vec3(0.0f, -1.0f, 0.0f));
    //plane->addChild(spotLight);

    // Directional
    glm::mat4 sunMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(-45.0f), glm::vec3(1.0f, 0.0f, 0.0f));

    // 2. Creiamo la luce (Nota: SPECULAR A 0.0f per testare il pavimento bianco!)
    Eng::Directional* directionalLight = new Eng::Directional("Sole", plane, sunMatrix,
        glm::vec4(0.2f, 0.2f, 0.2f, 1.0f),  // Ambient
        glm::vec4(1.0f, 1.0f, 1.0f, 1.0f),  // Diffuse
        glm::vec4(0.0f, 0.0f, 0.0f, 1.0f)   // Specular -> MESSO A ZERO PER ORA
    );

    //plane->addChild(directionalLight);

    // 5. CONTROLLO DI UNO SPECIFICO NODO. WASD + QE per muoversi
    eng.setControlledNode(omniLight);

    // Run
    

    // Release
    eng.free();

    // PULIZIA CORRETTA (Basta cancellare la root e la camera)
    delete plane; // Cancella a cascata Cube, Pyramid, Omni, Directional
    delete myCam;

    */

    std::cout << "\n[application terminated]" << std::endl;
    return 0;
}