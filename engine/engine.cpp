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
int windowId;

glm::mat4 perspective;
glm::mat4 ortho;

//global variable for client callback
static Eng::InputCallback clientCallback = nullptr;

static void (*clientKeyboardCallback)(int key) = nullptr;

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
    // FPS Variables
    bool showFrames = false;
    int frameCount;
    int lastTime;
    float fps;

    //flags
    bool initFlag;

    //display cb from client
    void (*displayCallback)();

    //keyboard cb from client
    void (*keyboardCallback)(int key);

    //vector containing all cameras (the implementation of the engine 'works' with 1 or 2 cameras)
    std::vector<Eng::Camera*> cameraPool;

    //index to identify the current active camera in the cameraPool
    size_t activeCameraIndex;

    //list of all Nodes present in the scene
    std::unique_ptr<Eng::List> sceneList;

    //pointer to the root to start render from there
    Eng::Node* root;

    /**
     * Constructor.
     */
    Reserved() :
        initFlag{ false },
        activeCameraIndex{ 0 },
        root{ nullptr },
        displayCallback{ nullptr },
        keyboardCallback{ nullptr },
        frameCount(0),
        lastTime(0),
        fps(0.0f)
    {
        // cameraPool viene lasciato vuoto di default.
        sceneList = std::make_unique<Eng::List>("Scene");
    }
};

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

void Eng::Base::engDisplayCallback() {
    Eng::Base::getInstance().internalRenderLoop();
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Init internal components.
 * @return TF
 */
bool Eng::Base::init(int argc, char* argv[], const char* windowName)
{
   // Already initialized?
   if (reserved->initFlag)
   {
      std::cout << "ERROR: engine already initialized" << std::endl;
      return false;
   }



   basicFreeglutInitialization(argc, argv, windowName);
   
   glutDisplayFunc(Eng::Base::engDisplayCallback);

   glutReshapeFunc(Eng::Base::engReshapeCallback);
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
    //manual error message to acknowledge that the display callback is missing
    if (reserved->displayCallback == nullptr) {
        std::cerr << "--------------------------------------------------" << std::endl;
        std::cerr << "[!] CRITICAL ERROR: No Display/Update callback set!" << std::endl;
        std::cerr << "    You must call eng.setDisplayCallback(...) " << std::endl;
        std::cerr << "    before calling eng.run()." << std::endl;
        std::cerr << "--------------------------------------------------" << std::endl;

        return;
    }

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

void Eng::Base::basicFreeglutInitialization(int argc, char* argv[], const char* windowName) {
    // Here you can initialize most of the graphics engine's dependencies and default settings...
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowPosition(100, 100);

    glutInit(&argc, argv);

    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    windowId = glutCreateWindow(windowName);

    // Global OpenGL settings:
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_CULL_FACE);

    glEnable(GL_NORMALIZE);

    glEnable(GL_TEXTURE_2D);

    glEnable(GL_LIGHTING);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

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
        std::cout << "NOOOOO" << std::endl;
        return nullptr;
    }

    // 2. Controlla se l'indice è valido
    if (reserved->activeCameraIndex >= reserved->cameraPool.size()) {
        std::cout << "NOOOOO" << std::endl;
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

void Eng::Base::engAddCamera(Eng::Camera* camera)
{
    reserved->cameraPool.push_back(camera);
}

void Eng::Base::engRenderScene(const glm::mat4& C) const
{
    reserved->sceneList->render(C);
}

void internalGlutSpecial(int key, int x, int y)
{
    if (clientCallback == nullptr) return;

    //initialize as fallback
    Eng::SpecialKey engineKey = Eng::SpecialKey::UNKNOWN;

    switch (key) {
    case GLUT_KEY_UP:
        engineKey = Eng::SpecialKey::UP;
        break;
    case GLUT_KEY_DOWN:
        engineKey = Eng::SpecialKey::DOWN;
        break;
    case GLUT_KEY_LEFT:
        engineKey = Eng::SpecialKey::LEFT;
        break;
    case GLUT_KEY_RIGHT:
        engineKey = Eng::SpecialKey::RIGHT;
        break;
    }

    //Send back to client in case something matches
    if (engineKey != Eng::SpecialKey::UNKNOWN) {
        clientCallback(engineKey);
    }
}

void internalGlutKeyboard(unsigned char key, int x, int y) {
    if (clientKeyboardCallback != nullptr) {
        clientKeyboardCallback(key);
    }
}

void Eng::Base::setSpecialKeyCallback(Eng::InputCallback callback) {
    clientCallback = callback;

    //setting to glut the client's side func for special keys
    glutSpecialFunc(internalGlutSpecial);
}

void Eng::Base::setKeyboardCallback(void(*keyboardCallback)(int key)) {
    clientKeyboardCallback = keyboardCallback;

    reserved->keyboardCallback = keyboardCallback;

    //setting to glut the client's side func for keyboard keys
    glutKeyboardFunc(internalGlutKeyboard);
}

void Eng::Base::internalRenderLoop() {

    //calculating and saving current fps
    if (reserved->showFrames) {
        reserved->frameCount++;
        int currentTime = glutGet(GLUT_ELAPSED_TIME);
        int timeInterval = currentTime - reserved->lastTime;

        if (timeInterval > 1000) {
            reserved->fps = reserved->frameCount / (timeInterval / 1000.0f);
            reserved->lastTime = currentTime;
            reserved->frameCount = 0;
        }
    }

    // 1. Update Logica Client
    if (!reserved->displayCallback) return;

    // 2. Render Engine (Codice ex-bababui)
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    //clean the scene list every frame
    reserved->displayCallback();

    if (reserved->showFrames) {
        std::string fpsString = "FPS: " + std::to_string((int)reserved->fps);

        renderLabel(Eng::Corners::BOTTOM_LEFT, fpsString, 3.0f);
    }

    endFrame(windowId);
}

void Eng::Base::endFrame(int windowId)
{
    glutSwapBuffers();
    glutPostWindowRedisplay(windowId);
}

void Eng::Base::toggleShowFrames()
{
    reserved->showFrames = !reserved->showFrames;
}

void Eng::Base::renderLabel(Eng::Corners corner, const std::string& text, float padding) {
    //get the current size of the window
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);

    int textWidth = 0;
    for (char c : text) {
        textWidth += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, c);
    }
    int textHeight = 18;

    float x = 0.0f;
    float y = 0.0f;

    // Calcolo X (Orizzontale)
    switch (corner) {
    case Corners::TOP_LEFT:
    case Corners::BOTTOM_LEFT:
        x = padding;
        break;
    case Corners::TOP_RIGHT:
    case Corners::BOTTOM_RIGHT:
        //x = w - textWidth - padding; removed padding to allow "stacked" text
        x = w - textWidth;
        break;
    }

    // Calcolo Y (Verticale) - Nota: In OpenGL (Ortho) 0 è in basso, h è in alto.
    switch (corner) {
    case Corners::BOTTOM_LEFT:
    case Corners::BOTTOM_RIGHT:
        y = padding; // Staccato dal fondo
        break;
    case Corners::TOP_LEFT:
    case Corners::TOP_RIGHT:
        y = h - textHeight - padding;
        break;
    }

    renderText(x, y, text);
}

void Eng::Base::renderText(float x, float y, const std::string& text) {
    // 1. Set orthographic projection:
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(ortho)); // Usa la matrice calcolata nel reshape

    // 2. Set ModelView to Identity:
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(glm::mat4(1.0f)));

    // 3. Disable lighting before rendering 2D text:
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    // Nello snippet non c'è glDisable(GL_DEPTH_TEST), ma per il testo 2D 
    // sopra al 3D è spesso necessario. Se vuoi essere FEDELE al 100% allo snippet
    // togli la riga sotto, ma il testo potrebbe compenetrare i modelli 3D.
    glDisable(GL_DEPTH_TEST);

    // 4. Write some text:
    glColor3f(1.0f, 1.0f, 1.0f); // Bianco
    glRasterPos2f(x, y);         // Posizione

    // Usiamo il loop caratteri (o glutBitmapString se preferisci il cast)
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    // 5. Reactivate lighting (Come da snippet):
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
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

void Eng::Base::moveNodeTo(Eng::Node* node, glm::vec3 newPosition)
{
    if (node == nullptr)
        return;

    glm::mat4 currentMatrix = node->getMatrix();

    //need vec4 to allow putting directly into the fourth column
    currentMatrix[3] = glm::vec4(newPosition, 1.0f);

    node->setMatrix(currentMatrix);
}

void Eng::Base::moveNodeDelta(Eng::Node* node, glm::vec3 delta)
{
    if (node == nullptr)
        return;

    glm::mat4 currentMatrix = node->getMatrix();

    //extract the current position
    glm::vec3 currentPosition = glm::vec3(currentMatrix[3]);

    //adding delta
    currentPosition += delta;

    //insert the new position in the matrix
    currentMatrix[3] = glm::vec4(currentPosition, 1.0f);
    
    //apply the new matrix
    node->setMatrix(currentMatrix);
}

void Eng::Base::rotateNode(Eng::Node* node, float degrees, glm::vec3 direction) {
    if (node == nullptr)
        return;

    // 1. Recupera la matrice attuale del nodo
    glm::mat4 currentMatrix = node->getMatrix();

    currentMatrix = glm::rotate(currentMatrix, glm::radians(degrees), direction);

    // 3. Applica la nuova matrice al nodo
    node->setMatrix(currentMatrix);
}

void Eng::Base::engRenderShadows(const glm::mat4& viewMatrix, Eng::Mesh* groundNode, float offset)
{
    if (!reserved->sceneList || groundNode == nullptr) return;

    // 1. Calcoliamo l'altezza del piano su cui proiettare (es. il tavolo o il pavimento)
    float groundY = groundNode->getWorldCoordinates()[3].y;

    // 2. Alziamo leggermente il piano di rendering dell'ombra per evitare Z-fighting col pavimento
    float shadowPlaneY = groundY + offset;

    // 3. Matrice di appiattimento (Schiaccia tutto a Y=0 e sposta all'altezza shadowPlaneY)
    glm::mat4 shadowMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, shadowPlaneY, 0.0f))
        * glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, 0.0f, 1.0f));

    // 4. Attiviamo la modalità ombra (Mesh nera)
    Eng::Mesh::shadowRenderMode = true;

    // 5. CHIAMATA FILTRATA:
    //    Passiamo la matrice combinata (Vista * Ombra)
    //    E passiamo 'groundY' come livello di taglio: disegnerà solo oggetti con Y > groundY
    reserved->sceneList->renderShadows(viewMatrix * shadowMatrix, groundY);

    // 6. Ripristino
    Eng::Mesh::shadowRenderMode = false;
    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
}