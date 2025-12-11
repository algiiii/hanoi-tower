/**
 * @file		engine.cpp
 * @brief	Graphics engine main file
 *
 * @author	Algisi Gabriele - Figatti Lorenzo - Mondini Manuela
 */



 //////////////
 // #INCLUDE //
 //////////////

    // Main include:
#include "engine.h"

// C/C++:
#include <iostream>   
#include <source_location>


#include <GL/freeglut.h>

//needed to be able to initialize ONE TIME
#include <FreeImage.h>


//da valutare se lasciare qua


// Context params:
int windowId;

glm::mat4 perspective;
glm::mat4 ortho;

// FPS Counter variables
int frameCount = 0;
int currentTime = 0;
int previousTime = 0;
float fps = 0.0f;

//SIGNATURES
void renderText(float x, float y, const std::string& text);


/////////////////////////
// RESERVED STRUCTURES //
/////////////////////////

/**
 * @brief Base class reserved structure (using PIMPL/Bridge design pattern https://en.wikipedia.org/wiki/Opaque_pointer).
 */
struct Eng::Base::Reserved
{
    // Flags:
    bool initFlag;

    //display cb from client
    void (*displayCallback)();

    std::vector<Eng::Camera*> cameraPool;

    
   size_t activeCameraIndex;

    std::unique_ptr<Eng::List> sceneList;

    Eng::Node* controlledNode;

    Eng::Node* root;

    /**
     * Constructor.
     */
    Reserved() :
        initFlag{ false },
        activeCameraIndex{ 0 },
        controlledNode{ nullptr },
        root{ nullptr },
        displayCallback{ nullptr }
    {
        // cameraPool viene lasciato vuoto di default.
        sceneList = std::make_unique<Eng::List>("Scene");
    }
};

//funzione usata solo per debug per vedere gli assi
void renderAxes()
{
    glDisable(GL_LIGHTING); // Disabilita le luci per avere colori puri
    glLineWidth(2.0f);      // Linee un po' più spesse

    glBegin(GL_LINES);
    // Asse X - ROSSO
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(100.0f, 0.0f, 0.0f); // Lunghezza 100

    // Asse Y - VERDE
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 100.0f, 0.0f);

    // Asse Z - BLU
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 100.0f);
    glEnd();

    //reset
    glColor3f(0.0f, 0.0f, 0.0f);

    glEnable(GL_LIGHTING); // Riabilita le luci se le usi
}

////////////////////////
// BODY OF CLASS Base //
////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Constructor.
 */
Eng::Base::Base() : reserved(std::make_unique<Eng::Base::Reserved>())
{
#ifdef _DEBUG   
    std::cout << "[+] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Destructor.
 */
Eng::Base::~Base()
{
#ifdef _DEBUG
    std::cout << "[-] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Gets a reference to the (unique) singleton instance.
 * @return reference to singleton instance
 */
Eng::Base ENG_API& Eng::Base::getInstance()
{
    static Base instance;
    return instance;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Set a display callback from the client environment
 * @return void
 */
void Eng::Base::setDisplayCallback(void (*callback)())
{
    reserved->displayCallback = callback;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//funzioni per spostare la camera
// --- GESTIONE INPUT ---

// Velocità di movimento e rotazione
const float MOVEMENT_SPEED = 5.0f;
const float ROTATION_SPEED = 2.0f; // Gradi

Eng::Node* Eng::Base::engGetFirstLight()
{
    return reserved->sceneList->peek();
}

void Eng::Base::engAddCamera(Eng::Camera* camera)
{
    if (camera == nullptr) return;

    reserved->cameraPool.push_back(camera);

    // Regola: Se è la prima camera aggiunta (indice 0), rendila ATTIVA.
    if (reserved->cameraPool.size() == 1) {
        reserved->activeCameraIndex = 0;
        // In un setup reale, dovresti anche gestire il reshape qui
        // per impostare le dimensioni corrette sulla nuova telecamera.
    }
}

// Callback per tasti standard (ASCII: W, A, S, D)
void keyboardCallback(unsigned char key, int x, int y)
{
    // Recupera la camera attiva
    Eng::Base& eng = Eng::Base::getInstance();

    // 1. Cerchiamo chi dobbiamo controllare
    Eng::Node* nodeToMove = eng.getControlledNode();

    // Se non abbiamo impostato nulla, usiamo la camera come fallback
    if (nodeToMove == nullptr) {
        nodeToMove = eng.engGetActiveCamera();
    }

    if (nodeToMove == nullptr) return; // Se non c'è neanche la camera, esci

    // Recupera la matrice attuale
    glm::mat4 currentMat = nodeToMove->getMatrix();

    // Modifica la matrice in base al tasto premuto (Coordinate Locali)
    // Nota: In OpenGL "avanti" è solitamente -Z
    switch (key)
    {
    case 'w': // Avanti
    case 'W':
        currentMat = glm::translate(currentMat, glm::vec3(0.0f, 0.0f, -MOVEMENT_SPEED));
        break;
    case 's': // Indietro
    case 'S':
        currentMat = glm::translate(currentMat, glm::vec3(0.0f, 0.0f, MOVEMENT_SPEED));
        break;
    case 'a': // Sinistra
    case 'A':
        currentMat = glm::translate(currentMat, glm::vec3(-MOVEMENT_SPEED, 0.0f, 0.0f));
        break;
    case 'd': // Destra
    case 'D':
        currentMat = glm::translate(currentMat, glm::vec3(MOVEMENT_SPEED, 0.0f, 0.0f));
        break;
        // Tasti extra utili
    case 'q': // Su (opzionale)
        currentMat = glm::translate(currentMat, glm::vec3(0.0f, MOVEMENT_SPEED, 0.0f));
        break;
    case 'e': // Giù (opzionale)
        currentMat = glm::translate(currentMat, glm::vec3(0.0f, -MOVEMENT_SPEED, 0.0f));
        break;
    case 'p':
        eng.toggleActiveCamera();
        break;
    case 27: // Tasto ESC per uscire
        glutLeaveMainLoop();
        break;
        // BONUS: Tasto 'TAB' (ASCII 9) per resettare il controllo sulla Camera
    case 9:
        eng.setControlledNode(nullptr); // Torna a controllare la camera
        std::cout << "Controllo: CAMERA" << std::endl;
        return;
    }

    // Applica le modifiche alla camera
    nodeToMove->setMatrix(currentMat);

    // Richiede il ridisegno della scena
    glutPostWindowRedisplay(windowId);
}

// Callback per tasti speciali (Freccette)
void specialCallback(int key, int x, int y)
{
    Eng::Camera* cam = Eng::Base::getInstance().engGetActiveCamera();
    if (cam == nullptr) return;

    glm::mat4 currentMat = cam->getMatrix();

    switch (key)
    {
    case GLUT_KEY_LEFT: // Ruota a sinistra (Y axis)
        currentMat = glm::rotate(currentMat, glm::radians(ROTATION_SPEED), glm::vec3(0.0f, 1.0f, 0.0f));
        break;
    case GLUT_KEY_RIGHT: // Ruota a destra (Y axis)
        currentMat = glm::rotate(currentMat, glm::radians(-ROTATION_SPEED), glm::vec3(0.0f, 1.0f, 0.0f));
        break;
    case GLUT_KEY_UP: // Guarda su (X axis)
        currentMat = glm::rotate(currentMat, glm::radians(ROTATION_SPEED), glm::vec3(1.0f, 0.0f, 0.0f));
        break;
    case GLUT_KEY_DOWN: // Guarda giù (X axis)
        currentMat = glm::rotate(currentMat, glm::radians(-ROTATION_SPEED), glm::vec3(1.0f, 0.0f, 0.0f));
        break;
    }

    cam->setMatrix(currentMat);
    glutPostWindowRedisplay(windowId);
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

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    //glEnable(GL_LIGHT0);

    // Disegna gli assi all'origine (0,0,0) del mondo SOLO IN DEBUG
    // 2. Applica la Camera

    glm::mat4 viewMatrix = glm::mat4(1.0f); // Fallback se non c'è camera
    if (cam != nullptr) {
        cam->apply(); // Carica la Proiezione e la Vista

        // Salviamo la View Matrix per passarla alla scena!
        viewMatrix = glm::inverse(cam->getWorldCoordinates());
    }

#ifdef _DEBUG
    renderAxes();
#endif



    if (root != nullptr) {
        //!!!!!!!!!SOLTANTO UNA CHIAMATA ALLA ROOT!!!!!!!!
        eng.engRenderScene(viewMatrix);
    }

    frameCount++;
    // glutGet(GLUT_ELAPSED_TIME) ritorna millisecondi dall'avvio
    currentTime = glutGet(GLUT_ELAPSED_TIME);

    // Aggiorna ogni 1000 ms (1 secondo)
    int timeInterval = currentTime - previousTime;
    if (timeInterval > 1000) {
        fps = frameCount / (timeInterval / 1000.0f);
        previousTime = currentTime;
        frameCount = 0;

        // Opzionale: Stampa su terminale
        // std::cout << "FPS: " << fps << std::endl; 
    }

    // --- DISEGNO SU SCHERMO ---
    // Crea la stringa (es. "FPS: 60.00")
    std::string fpsString = "FPS: " + std::to_string((int)fps);

    // Disegna in alto a sinistra (x=10, y = altezza - 20)
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    renderText(10, h - 20, fpsString);

    glutSwapBuffers();
    glutPostWindowRedisplay(windowId);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Init internal components.
 * @return TF
 */
bool Eng::Base::init(int argc, char* argv[])
{
   // Already initialized?
   if (reserved->initFlag)
   {
      std::cout << "ERROR: engine already initialized" << std::endl;
      return false;
   }
   //TEST
   
   basicFreeglutInitialization(argc, argv);


   
   glutReshapeFunc(Eng::Base::engReshapeCallback);
   glutDisplayFunc(bababui); //--------

    //PROVE
    glutKeyboardFunc(keyboardCallback); // Registra WASD
    glutSpecialFunc(specialCallback);   // Registra Freccette

    ///TEST

    // Done:
    std::cout << "[>] " << LIB_NAME << " initialized" << std::endl;
    reserved->initFlag = true;
    return true;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Run method that start the freeglutmainloop method
 * @return TF
 */
void Eng::Base::run()
{
    glutMainLoop();
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Free internal components.
 * @return TF
 */
bool Eng::Base::free()
{
    // Not initialized?
    if (!reserved->initFlag)
    {
        std::cout << "ERROR: engine not initialized" << std::endl;
        return false;
    }

    // Here you can properly dispose of any allocated resource (including third-party dependencies)...
    reserved->sceneList->emptyList();

    FreeImage_DeInitialise();

    // Done:
    std::cout << "[<] " << LIB_NAME << " deinitialized" << std::endl;
    reserved->initFlag = false;
    return true;
}

void Eng::Base::basicFreeglutInitialization(int argc, char* argv[]) {
    // Here you can initialize most of the graphics engine's dependencies and default settings...
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowPosition(100, 100);

    glutInit(&argc, argv);

    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    windowId = glutCreateWindow("PROGETTO GRAFICA");

    // Global OpenGL settings:
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_CULL_FACE);

    glEnable(GL_NORMALIZE);

    glEnable(GL_TEXTURE_2D);

    // Init FreeImage
    FreeImage_Initialise();
}

void Eng::Base::engLoadSceneFromOVO(std::string path)
{
    Eng::OvoReader* ovorReader = new Eng::OvoReader();

    Eng::Node* root = ovorReader->readFile(path);

    this->setSceneRoot(root);
}


/////////////////////
// OPENGL WRAPPERS //
/////////////////////

void Eng::Base::engSetWindowName(char* name) {
    if (reserved->initFlag)
    {
        windowId = glutCreateWindow(name);
    }
}

void Eng::Base::engSetColor(float r, float g, float b, float z) {
    if (reserved->initFlag)
    {
        glClearColor(r, g, b, z);
    }
}

void Eng::Base::engSwapBuffers() {
    if (reserved->initFlag)
    {
        glutSwapBuffers();
    }
}

void Eng::Base::engSwitchLight(unsigned int nr, bool lightOn) {
    if (reserved->initFlag)
    {
        lightOn ? glEnable(nr) : glDisable(nr);
    }
}

void Eng::Base::engReshapeCallback(int width, int height)
{
    glViewport(0, 0, width, height);

    // 1. Gestione variabili globali (Legacy/Fallback)
    // Utile se non hai settato nessuna camera tramite setCamera
    if (height != 0) { // Prevenzione divisione per zero
        perspective = glm::perspective(glm::radians(90.0f), (float)width / (float)height, 1.0f, 100.0f);
        ortho = glm::ortho(0.0f, (float)width, 0.0f, (float)height, -1.0f, 1.0f);
    }

    // 2. Gestione CAMERA ATTIVA (Engine moderno)
    // Accediamo all'istanza singleton per arrivare a reserved
    Eng::Base& instance = getInstance();
    Eng::Camera* activeCam = instance.engGetActiveCamera(); // Usa il nuovo getter

    if (activeCam != nullptr)
    {
        // Aggiorniamo width e height della camera così ricalcola la matrice corretta
        activeCam->setWidth((float)width);
        activeCam->setHeight((float)height);
    }
}

void Eng::Base::engAddToSceneList(Eng::Node* obj, glm::mat4 m)
{
    reserved->sceneList.get()->pass(obj, m);
}

Eng::Camera* Eng::Base::engGetActiveCamera()
{
    // 1. Controlla se il pool è vuoto
    if (reserved->cameraPool.empty()) {
        return nullptr;
    }

    // 2. Controlla se l'indice è valido
    if (reserved->activeCameraIndex >= reserved->cameraPool.size()) {
        // Questo non dovrebbe succedere se la logica è corretta, 
        // ma è una buona salvaguardia.
        return nullptr;
    }

    // 3. Ritorna la telecamera all'indice attivo
    return reserved->cameraPool[reserved->activeCameraIndex];
}

void Eng::Base::toggleActiveCamera()
{
    // 1. Deve esserci almeno una telecamera per fare lo switch
    if (reserved->cameraPool.size() < 2) {
        return; // Non c'è niente da scambiare
    }

    // 2. Incrementa l'indice della telecamera attiva
    reserved->activeCameraIndex++;

    // 3. Esegui il wrapping circolare
    // Se l'indice supera la dimensione del pool, torna a 0.
    if (reserved->activeCameraIndex >= reserved->cameraPool.size()) {
        reserved->activeCameraIndex = 0;
    }

#ifdef _DEBUG
    std::cout << "Camera: Switch alla telecamera indice [" << reserved->activeCameraIndex << "]" << std::endl;
#endif

    // Suggerimento: Dopo lo switch, ricalcola la matrice di proiezione per la nuova camera
    // (potrebbe avere parametri diversi). Puoi chiamare il Reshape Callback.
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    if (w > 0 && h > 0) {
        engReshapeCallback(w, h);
    }
}

void Eng::Base::engRenderScene(const glm::mat4& C) const
{
    reserved->sceneList->render(C);
}

void renderText(float x, float y, const std::string& text) {
    // 1. Salva lo stato corrente
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING); // Testo deve essere bianco puro, non illuminato
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST); // Il testo deve stare SOPRA a tutto 

    // 2. Passa in modalità 2D (Proiezione Ortografica)
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    gluOrtho2D(0, w, 0, h); // Coordinate pixel (0,0 in basso a sx)

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // 3. Disegna il testo
    glColor3f(1.0f, 1.0f, 1.0f); // Bianco
    glRasterPos2f(x, y);         // Posizione in pixel
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    // 4. Ripristina lo stato precedente (Torna in 3D)
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST); // Riabilita profondità
    glPopAttrib(); // Ripristina luci e colori
}

void Eng::Base::setControlledNode(Eng::Node* node) {
    reserved->controlledNode = node;
}

Eng::Node* Eng::Base::getControlledNode() {
    return reserved->controlledNode;
}

void Eng::Base::setSceneRoot(Eng::Node* root) {
    reserved->root = root;
}

Eng::Node* Eng::Base::getSceneRoot() {
    return reserved->root;
}

Eng::List* Eng::Base::getSceneList() {
    if (reserved == nullptr || reserved->sceneList == nullptr) {
        return nullptr;
    }

    // .get() estrae il puntatore "grezzo" (raw pointer) dallo unique_ptr
    return reserved->sceneList.get();
}