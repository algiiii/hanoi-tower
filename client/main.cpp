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

//globale variables for the disks (easier to access)
std::vector<Eng::Node*> allDisks;

Eng::Node* nodeToMove;

Eng::Base& eng = Eng::Base::getInstance();

Eng::Node* root;

short unsigned int currentStick;

bool isDiskPicked = false;

// Variabili per il messaggio di errore
bool showError = false;
int errorTimerFrames = 0;       // Contatore di frame
const int ERROR_DURATION = 120; // Durata in frame (es. 120 frame a 60fps = 2 secondi)

// Parametri Fisici
float diskThickness = 5.0f;   // Spessore di un disco (Regolalo se serve)
float hoverHeight = 60.0f;    // Altezza ASSOLUTA dove il disco deve "galleggiare"
int pickedDiskLevel = 0;      // Livello da cui ho preso il disco

// Context params:
int windowId;

//Needed structures to implement the game logics
std::vector<Eng::Node*> stack1; //<-- initially, all disks are here
std::vector<Eng::Node*> stack2;
std::vector<Eng::Node*> stack3;

std::vector<Eng::Node*>* getStackByIndex(int index) {
    if (index == 0) return &stack1;
    if (index == 1) return &stack2;
    if (index == 2) return &stack3;
    return nullptr;
}

// Helper: Estrae il numero dal nome del disco (es. "Disk01" -> 1) per confrontare le grandezze
int getDiskSize(Eng::Node* node) {
    if (node == nullptr) return 999; // Valore alto se nullo
    std::string name = node->getName();
    // Assumiamo che il nome sia "DiskXX" (es. Disk01), prendiamo gli ultimi caratteri
    try {
        std::string numberPart = name.substr(4);
        return std::stoi(numberPart);
    }
    catch (...) {
        return 0;
    }
}


void keyboardCallback(int key)
{
    Eng::Base& eng = Eng::Base::getInstance();
    float moveStepX = 41.0f; // Distanza tra gli stick

    switch (key) {
    case ' ':
    {
        std::vector<Eng::Node*>* currentStackVec = getStackByIndex(currentStick);

        if (!isDiskPicked)
        {
            // --- PICK (PRENDERE) ---
            if (currentStackVec->empty()) return;

            nodeToMove = currentStackVec->back();

            // 1. Calcolo a che altezza si trova ORA il disco
            // (Numero di dischi sotto * spessore)
            pickedDiskLevel = (int)currentStackVec->size() - 1;
            float currentY = pickedDiskLevel * diskThickness;

            // 2. Calcolo quanto devo salire per arrivare ESATTAMENTE a hoverHeight (60)
            // Delta = Destinazione - PosizioneAttuale
            float deltaUp = hoverHeight - currentY;

            eng.moveNodeDelta(nodeToMove, glm::vec3(0.0f, deltaUp, 0.0f));

            // Aggiorno lo stato
            currentStackVec->pop_back();
            isDiskPicked = true;
            std::cout << "Preso! Salito di: " << deltaUp << " (Quota: " << hoverHeight << ")" << std::endl;
        }
        else
        {
            // --- DROP (APPOGGIARE) ---
            bool canDrop = false;

            // Regole Hanoi
            if (currentStackVec->empty()) {
                canDrop = true;
            }
            else {
                Eng::Node* topDisk = currentStackVec->back();
                if (getDiskSize(nodeToMove) < getDiskSize(topDisk)) {
                    canDrop = true;
                }
            }

            if (canDrop) {
                // 1. Calcolo a che altezza dovrà finire il disco
                int destLevel = (int)currentStackVec->size();
                float targetY = destLevel * diskThickness;

                // 2. Calcolo quanto devo scendere partendo da hoverHeight (60)
                // Delta = Destinazione - PosizioneAttuale (che ora è 60)
                float deltaDown = targetY - hoverHeight;

                eng.moveNodeDelta(nodeToMove, glm::vec3(0.0f, deltaDown, 0.0f));

                // Aggiorno lo stato
                currentStackVec->push_back(nodeToMove);
                nodeToMove = nullptr;
                isDiskPicked = false;

                std::cout << "Appoggiato! Sceso di: " << deltaDown << " (Nuova Y: " << targetY << ")" << std::endl;
            }
            else {
                showError = true;
                errorTimerFrames = ERROR_DURATION;
                std::cout << "Mossa non valida!" << std::endl;
            }
        }
    }
    break;

    case 'a':
        if (currentStick > 0) {
            currentStick--;
            if (isDiskPicked && nodeToMove != nullptr) {
                eng.moveNodeDelta(nodeToMove, glm::vec3(-moveStepX, 0.0f, 0.0f));
            }
        }
        break;

    case 'd':
        if (currentStick < 2) {
            currentStick++;
            if (isDiskPicked && nodeToMove != nullptr) {
                eng.moveNodeDelta(nodeToMove, glm::vec3(moveStepX, 0.0f, 0.0f));
            }
        }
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

 //display callback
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

    //texts area
    
    if (showError && errorTimerFrames > 0) {
        // Disegna il testo
        eng.renderLabel(Eng::Corners::BOTTOM_RIGHT, "Move not permitted!", 3.0f);

        // Decrementa il timer
        errorTimerFrames--;

        // Se il tempo è finito, spegni l'errore
        if (errorTimerFrames <= 0) {
            showError = false;
        }
    }
    
    eng.renderLabel(Eng::Corners::TOP_RIGHT, "A->move left | D->move right", 3.0f);
}

void initializeDisks()
{
    // 1. Ottieni l'istanza dell'engine e la root
    Eng::Base& eng = Eng::Base::getInstance();
    Eng::Node* root = eng.getSceneRoot();

    if (root == nullptr) {
        std::cerr << "[ERRORE] Root della scena non trovata!" << std::endl;
        return;
    }

    // 2. Assicurati che i vettori siano puliti
    allDisks.clear();
    stack1.clear();
    stack2.clear();
    stack3.clear();

    // 3. Ciclo per trovare i dischi (Disk01, Disk02, ...)
    int i = 1;
    while (true) {
        std::string name = "Disk";
        if (i < 10) name += "0";
        name += std::to_string(i);

        Eng::Node* foundDisk = root->getNodeByName(name);

        if (foundDisk != nullptr) {
            allDisks.push_back(foundDisk);
            std::cout << "Trovato: " << name << std::endl;
        }
        else {
            break;
        }
        i++;
    }

    //we also add all the disks to the first stick , IN REVERSED OREDER
    if (!allDisks.empty()) {
        for (int k = allDisks.size() - 1; k >= 0; k--) {
            stack1.push_back(allDisks.at(k));
        }
    }

    //lets put our cursor to the first stick
    currentStick = 0;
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
    
    eng.engLoadSceneFromOVO("model/GraphicsProject.ovo");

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

    //initializign the disks structure
    initializeDisks();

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