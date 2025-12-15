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

Eng::Node* cursor;

Eng::Mesh* table; //for showing shadows

Eng::Perspective* myCam;

Eng::Perspective* myCam2;

Eng::Spot* spotLight;

short unsigned int currentStick;

bool cameraMode = false;

bool isDiskPicked = false;

// Variabili per il messaggio di errore
bool showError = false;
int errorTimerFrames = 0;       // Contatore di frame
const int ERROR_DURATION = 120; // Durata in frame (es. 120 frame a 60fps = 2 secondi)

// Parametri Fisici
float diskThickness = 5.0f;   // Spessore di un disco (Regolalo se serve)
float hoverHeight = 60.0f;    // Altezza ASSOLUTA dove il disco deve "galleggiare"
int pickedDiskLevel = 0;      // Livello da cui ho preso il disco
float moveStepX = 40.0f;

Eng::Material* previousMaterial;

void reset();

// Undo - Redo system
struct MoveAction {
    Eng::Node* diskNode;
    int fromStackIndex;
    int toStackIndex;
};

// Cronologia
std::vector<MoveAction> undoStack;
std::vector<MoveAction> redoStack;

// Variabile per ricordare da dove abbiamo preso il disco corrente
int tempSourceStick = -1;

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

void performUndo() {
    if (undoStack.empty() || isDiskPicked) return; // Non fare undo mentre hai un disco in mano

    // 1. Prendi l'ultima azione
    MoveAction lastAction = undoStack.back();
    undoStack.pop_back();

    // 2. Logica Inversa: Sposta dal 'toStack' al 'fromStack'
    std::vector<Eng::Node*>* currentStack = getStackByIndex(lastAction.toStackIndex);
    std::vector<Eng::Node*>* previousStack = getStackByIndex(lastAction.fromStackIndex);

    // Rimuovi dalla destinazione attuale
    currentStack->pop_back();

    // Calcolo Delta Visivo per tornare indietro
    // X: Differenza tra gli stick * 41.0f
    float deltaX = (lastAction.fromStackIndex - lastAction.toStackIndex) * 41.0f;

    // Y: Altezza nuova destinazione - Altezza attuale
    float currentY = (currentStack->size()) * diskThickness; // Era sopra a questo livello
    float targetY = (previousStack->size()) * diskThickness;
    float deltaY = targetY - currentY;

    // Muovi visivamente
    Eng::Base::getInstance().moveNodeDelta(lastAction.diskNode, glm::vec3(deltaX, deltaY, 0.0f));

    // Aggiungi alla pila di destinazione (quella originale)
    previousStack->push_back(lastAction.diskNode);

    // 3. Aggiungi alla Redo Stack
    redoStack.push_back(lastAction);

    std::cout << "UNDO eseguito." << std::endl;
}

void performRedo() {
    if (redoStack.empty() || isDiskPicked) return;

    // 1. Prendi l'azione da rifare
    MoveAction nextAction = redoStack.back();
    redoStack.pop_back();

    // 2. Logica: Sposta dal 'fromStack' al 'toStack' (Come l'originale)
    std::vector<Eng::Node*>* sourceStack = getStackByIndex(nextAction.fromStackIndex);
    std::vector<Eng::Node*>* destStack = getStackByIndex(nextAction.toStackIndex);

    sourceStack->pop_back();

    // Calcolo Delta Visivo
    float deltaX = (nextAction.toStackIndex - nextAction.fromStackIndex) * 41.0f;

    float currentY = (sourceStack->size()) * diskThickness;
    float targetY = (destStack->size()) * diskThickness;
    float deltaY = targetY - currentY;

    Eng::Base::getInstance().moveNodeDelta(nextAction.diskNode, glm::vec3(deltaX, deltaY, 0.0f));

    destStack->push_back(nextAction.diskNode);

    // 3. Rimetti nello stack Undo
    undoStack.push_back(nextAction);

    std::cout << "REDO eseguito." << std::endl;
}


void keyboardCallback(int key)
{

    if (key == 'c' || key == 'C') {
        //toggle camera mode
        cameraMode = !cameraMode;
        return;
    }
    
    if (cameraMode == false) {
        switch (key) {

            // --- UNDO / REDO ---
        case 'z': // Undo
        case 'Z':
            performUndo();
            break;
        case 'r': // Redo
        case 'R':
            performRedo();
            break;
            // -------------------

        case ' ':
        {
            std::vector<Eng::Node*>* currentStackVec = getStackByIndex(currentStick);

            if (!isDiskPicked)
            {
                // --- PICK ---
                if (currentStackVec->empty()) return;

                nodeToMove = currentStackVec->back();

                //save previous material
                previousMaterial = ((Eng::Mesh*)nodeToMove)->getMaterial();

                //super white
                ((Eng::Mesh*)nodeToMove)->setMaterial(new Eng::Material("SelectedDisk", glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 100.0f));

                // !!! SALVIAMO DA DOVE VIENE !!!
                tempSourceStick = currentStick;

                pickedDiskLevel = (int)currentStackVec->size() - 1;
                float currentY = pickedDiskLevel * diskThickness;
                float deltaUp = hoverHeight - currentY;

                eng.moveNodeDelta(nodeToMove, glm::vec3(0.0f, deltaUp, 0.0f));

                currentStackVec->pop_back();
                isDiskPicked = true;
                std::cout << "Preso dallo stick " << tempSourceStick << std::endl;
            }
            else
            {
                // --- DROP ---
                bool canDrop = false;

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
                    int destLevel = (int)currentStackVec->size();
                    float targetY = destLevel * diskThickness;
                    float deltaDown = targetY - hoverHeight;

                    //restore previous material
                    ((Eng::Mesh*)nodeToMove)->setMaterial(previousMaterial);

                    eng.moveNodeDelta(nodeToMove, glm::vec3(0.0f, deltaDown, 0.0f));

                    currentStackVec->push_back(nodeToMove);

                    // !!! REGISTRAZIONE MOSSA PER UNDO !!!
                    // Se lo stick di destinazione è diverso da quello di partenza (o anche se è lo stesso, tecnicamente è una mossa)
                    if (tempSourceStick != -1) {
                        MoveAction action;
                        action.diskNode = nodeToMove;
                        action.fromStackIndex = tempSourceStick;
                        action.toStackIndex = currentStick;

                        undoStack.push_back(action);

                        // IMPORTANTE: Se fai una nuova mossa, la "Redo" non è più valida
                        redoStack.clear();
                    }

                    nodeToMove = nullptr;
                    isDiskPicked = false;
                    tempSourceStick = -1; // Reset

                    std::cout << "Appoggiato!" << std::endl;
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
                //lets also move the cursor and the spotlight
                eng.moveNodeDelta(cursor, glm::vec3(-moveStepX, 0.0f, 0.0f));
                eng.moveNodeDelta(spotLight, glm::vec3(-moveStepX, 0.0f, 0.0f));
            }
            break;

        case 'd':
            if (currentStick < 2) {
                currentStick++;
                if (isDiskPicked && nodeToMove != nullptr) {
                    eng.moveNodeDelta(nodeToMove, glm::vec3(moveStepX, 0.0f, 0.0f));
                }
                //lets also move the cursor and the spotlight
                eng.moveNodeDelta(cursor, glm::vec3(moveStepX, 0.0f, 0.0f));
                eng.moveNodeDelta(spotLight, glm::vec3(moveStepX, 0.0f, 0.0f));
            }
            break;
        case 'p':
            eng.toggleActiveCamera();
            break;
        case 'g':
            reset();
            break;
        }
    }
    else {
        // --- CAMERA LOGIC (FREE FLY) ---
        Eng::Camera* cameraToMove = eng.engGetActiveCamera();
        if (cameraToMove == nullptr) return;

        float speed = 5.0f; // Velocità movimento

        // 1. Ottieni la matrice attuale della camera (che contiene la sua rotazione)
        glm::mat4 mat = cameraToMove->getMatrix();

        // 2. Estrai i vettori direzionali LOCALI (normalizzati per sicurezza)
        // mat[0] = Asse X locale (Destra)
        // mat[1] = Asse Y locale (Alto)
        // mat[2] = Asse Z locale (Indietro -> Quindi -mat[2] è Avanti)

        glm::vec3 right = glm::normalize(glm::vec3(mat[0]));
        glm::vec3 forward = -glm::normalize(glm::vec3(mat[2]));
        glm::vec3 up = glm::normalize(glm::vec3(mat[1]));

        glm::vec3 finalDelta(0.0f); // Il vettore spostamento finale

        switch (key) {

            // MOVIMENTO LATERALE (Usa il vettore Right)
        case 'a':
        case 'A':
            finalDelta -= right * speed; // Vai a sinistra (-Right)
            break;
        case 'd':
        case 'D':
            finalDelta += right * speed; // Vai a destra (+Right)
            break;

            // MOVIMENTO AVANTI/INDIETRO (Usa il vettore Forward)
        case 'w':
        case 'W':
            finalDelta += forward * speed; // Vai dove guardi
            break;
        case 's':
        case 'S':
            finalDelta -= forward * speed; // Vai indietro
            break;

            // SALITA/DISCESA (Usa il vettore Up locale per volare, o (0,1,0) per ascensore)
        case 'q':
        case 'Q':
            finalDelta += up * speed; // Sale (fly up)
            break;
        case 'e':
        case 'E':
            finalDelta -= up * speed; // Scende (fly down)
            break;
        }

        // 3. Applica lo spostamento calcolato
        // moveNodeDelta somma semplicemente i vettori, ma ora finalDelta è calcolato
        // sugli assi giusti, quindi il risultato sarà corretto nel mondo.
        if (finalDelta != glm::vec3(0.0f)) {
            eng.moveNodeDelta(cameraToMove, finalDelta);
        }
    }
}

// Callback per tasti speciali (Freccette)
void specialCallback(Eng::SpecialKey key)
{
    Eng::Camera* cameraToRotate = eng.engGetActiveCamera();
    float degrees = 2.0f;

    switch (key) {
    case Eng::SpecialKey::LEFT:
        eng.rotateNode(cameraToRotate, -10.0f, glm::vec3(0.0f, -degrees, 0.0f));
        break;
    case Eng::SpecialKey::RIGHT:
        eng.rotateNode(cameraToRotate, -10.0f, glm::vec3(0.0f, degrees, 0.0f));
        break;
    case Eng::SpecialKey::UP:
        eng.rotateNode(cameraToRotate, -10.0f, glm::vec3(-degrees, 0.0f, 0.0f));
        break;
    case Eng::SpecialKey::DOWN:
        eng.rotateNode(cameraToRotate, -10.0f, glm::vec3(degrees, 0.0f, 0.0f));
        break;
    }
}

 //display callback
void bababui()
{
    Eng::Camera* cam = eng.engGetActiveCamera();
    root = eng.getSceneRoot(); // Recuperiamo la radice
    cursor = root->getNodeByName("Cursor");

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

    //shadows

    //taking table from the scene
    table = (Eng::Mesh*) root->getNodeByName("Room");

    eng.engRenderShadows(viewMatrix, table, 1.5f);

    //TEXT AREA
    eng.renderLabel(Eng::Corners::TOP_RIGHT, "A->move left | D->move right", 5.0f);
    eng.renderLabel(Eng::Corners::TOP_RIGHT, "Z->undo move | R->redo move", 25.0f);
    eng.renderLabel(Eng::Corners::TOP_RIGHT, "[arrows]->move camera view", 45.0f);
    eng.renderLabel(Eng::Corners::TOP_RIGHT, "[SPACE]->pick/relase disk", 65.0f);
    eng.renderLabel(Eng::Corners::TOP_RIGHT, "C->toggle camera mode", 85.0f);
    eng.renderLabel(Eng::Corners::TOP_RIGHT, "R->reset", 105.0f);

    if (cameraMode == true) {
        //print in bottom right corner
        eng.renderLabel(Eng::Corners::BOTTOM_RIGHT, "--CAMERA MODE--", 5.0f);
    }
}

void reset()
{
    // 1. GESTIONE DEL DISCO "IN MANO" (Se stavi trasportando qualcosa)
    if (isDiskPicked && nodeToMove != nullptr) {
        // Ripristina il materiale originale (toglie il bianco "selezionato")
        ((Eng::Mesh*)nodeToMove)->setMaterial(previousMaterial);
    }

    // Resetta variabili di stato del gioco
    isDiskPicked = false;
    nodeToMove = nullptr;
    tempSourceStick = -1;
    showError = false;
    errorTimerFrames = 0;

    // 2. SVUOTA LA CRONOLOGIA (Non puoi fare undo dopo un reset)
    undoStack.clear();
    redoStack.clear();

    // 3. RESET DEL CURSORE
    // Calcoliamo quanto dista il cursore dall'origine (stick 0) e lo spostiamo indietro
    if (cursor != nullptr) {
        float cursorReturnDelta = -(currentStick * moveStepX);
        if (cursorReturnDelta != 0.0f) {
            eng.moveNodeDelta(cursor, glm::vec3(cursorReturnDelta, 0.0f, 0.0f));
        }
    }
    currentStick = 0; // Logicamente il cursore ora è sullo stick 0

    // 4. RESET LOGICO DELLE PILE
    stack1.clear();
    stack2.clear();
    stack3.clear();

    // 5. RIPOSIZIONAMENTO VISIVO E LOGICO DEI DISCHI
    // Dobbiamo rimettere tutti i dischi nello stack1, dal più grande al più piccolo.
    // 'allDisks' contiene i dischi in ordine di "trovamento" (Disk01, Disk02...).
    // Disk01 è il più piccolo (alto), l'ultimo è il più grande (basso).

    // Iteriamo al contrario come nell'initialize (dal più grande al più piccolo)
    if (!allDisks.empty()) {
        for (int k = allDisks.size() - 1; k >= 0; k--) {
            Eng::Node* disk = allDisks.at(k);

            // Aggiungi logicamente alla pila 1
            stack1.push_back(disk);

            // --- CALCOLO POSIZIONE VISIVA ---
            // Dove deve andare il disco?
            // X: 0.0f (Stick 1 è l'origine)
            // Y: (Indice nella pila) * spessore
            // Z: 0.0f
            int stackIndex = (int)stack1.size() - 1; // Indice attuale (0 per il primo inserito)

            float targetX = 0.0f;
            float targetY = stackIndex * diskThickness;
            float targetZ = 0.0f;

            // Otteniamo la posizione ATTUALE del disco dal mondo 3D
            // La matrice di trasformazione contiene la posizione nella 4a colonna (index 3)
            glm::mat4 currentMatrix = disk->getMatrix();
            glm::vec3 currentPos = glm::vec3(currentMatrix[3]);

            // Calcoliamo il delta (Vettore spostamento: Destinazione - Origine)
            glm::vec3 delta = glm::vec3(targetX, targetY, targetZ) - currentPos;

            // Muoviamo il disco
            eng.moveNodeDelta(disk, delta);
        }
    }

    std::cout << "--- PARTITA RESETTATA ---" << std::endl;
}

void initialize()
{
    // 1. Ottieni l'istanza dell'engine e la root
    root = eng.getSceneRoot();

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

    //for the purpose of the assignment, we need a light to move interactively
    spotLight = (Eng::Spot*) root->getNodeByName("SpotCone");
    //spotLight->setCutoff(15.0f);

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
    myCam = new Eng::Perspective("MainCam", nullptr, cameraMatrix, 0.1f, 1000.0f, 800, 600, 45.0f);
    eng.engAddCamera(myCam);

    glm::vec3 camPos2 = glm::vec3(-50.0f, 40.0f, -120.0f);
    glm::vec3 camTarget2 = glm::vec3(0.0f, 20.0f, 0.0f);
    glm::vec3 camUp2 = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 cameraMatrix2 = glm::inverse(glm::lookAt(camPos2, camTarget2, camUp2));
    myCam2 = new Eng::Perspective("SecondaryCam", nullptr, cameraMatrix2, 0.1f, 1000.0f, 800, 600, 35.0f);
    eng.engAddCamera(myCam2);

    //initializing the structures
    initialize();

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