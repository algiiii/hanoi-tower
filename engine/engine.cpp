/**
 * @file        engine.cpp
 * @brief       Graphics engine main file
 *
 * @author      Algisi Gabriele - Figatti Lorenzo - Mondini Manuela
 */

 ////////////////
 // #INCLUDE   //
 ////////////////

#include "engine.h"

// C/C++:
#include <iostream>   
#include <source_location>


#include <GL/freeglut.h>

//needed to be able to initialize ONE TIME
#include <FreeImage.h>

//da valutare se lasciare qua
int windowId;

glmL::mat4 perspective;
glmL::mat4 ortho;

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
    /** @brief show frames per second */
    bool showFrames = false;
    /** @brief frame counter */
    int frameCount;
    /** @brief last time fps was calculated */
    int lastTime;
    /** @brief frames per second */
    float fps;

    /** @brief initialization flag */
    bool initFlag;

    /** @brief display callback from client */
    void (*displayCallback)();

    /** @brief keyboard callback from client */
    void (*keyboardCallback)(int key);

    /** @brief vector containing all cameras */
    std::vector<Eng::Camera*> cameraPool;

    /** @brief index to identify the current active camera in the cameraPool */
    size_t activeCameraIndex;

    /** @brief list of all Nodes present in the scene */
    std::unique_ptr<Eng::List> sceneList;

    /** @brief pointer to the root to start render from there */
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

void Eng::Base::engSwitchLight(unsigned int nr, bool lightOn)
{
    if (reserved->initFlag)
    {
        lightOn ? glEnable(nr) : glDisable(nr);
    }
}

void Eng::Base::engReshapeCallback(int width, int height)
{
    glViewport(0, 0, width, height);

    if (height != 0) {
        perspective = glm::perspective(glm::radians(90.0f), (float)width / (float)height, 1.0f, 100.0f);
        ortho = glm::ortho(0.0f, (float)width, 0.0f, (float)height, -1.0f, 1.0f);
    }

    Eng::Base& instance = getInstance();
    Eng::Camera* activeCam = instance.engGetActiveCamera();

    if (activeCam != nullptr)
    {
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
    if (reserved->cameraPool.empty()) {
        std::cout << "NOOOOO" << std::endl;
        return nullptr;
    }

    if (reserved->activeCameraIndex >= reserved->cameraPool.size()) {
        std::cout << "NOOOOO" << std::endl;
        return nullptr;
    }

    return reserved->cameraPool[reserved->activeCameraIndex];
}

void Eng::Base::toggleActiveCamera()
{
    if (reserved->cameraPool.size() < 2) {
        return;
    }

    reserved->activeCameraIndex++;

    if (reserved->activeCameraIndex >= reserved->cameraPool.size()) {
        reserved->activeCameraIndex = 0;
    }

#ifdef _DEBUG
    std::cout << "Camera: Switch alla telecamera indice [" << reserved->activeCameraIndex << "]" << std::endl;
#endif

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
#ifdef _WINDOWS
    OutputDebugStringA("[Base] engRenderScene CALLED\n");
#endif

    reserved->sceneList->render(C);
}

void internalGlutSpecial(int key, int x, int y)
{
    if (clientCallback == nullptr) return;

    //initialize as fallback
    Eng::SpecialKey engineKey = Eng::SpecialKey::UNKNOWN;

    switch (key) {
    case GLUT_KEY_UP:    engineKey = Eng::SpecialKey::UP;    break;
    case GLUT_KEY_DOWN:  engineKey = Eng::SpecialKey::DOWN;  break;
    case GLUT_KEY_LEFT:  engineKey = Eng::SpecialKey::LEFT;  break;
    case GLUT_KEY_RIGHT: engineKey = Eng::SpecialKey::RIGHT; break;
    }

    //Send back to client in case something matches
    if (engineKey != Eng::SpecialKey::UNKNOWN) {
        clientCallback(engineKey);
    }
}

static void internalGlutKeyboard(unsigned char key, int x, int y)
{
    if (clientKeyboardCallback != nullptr) {
        clientKeyboardCallback(key);
    }
}

void Eng::Base::setSpecialKeyCallback(Eng::InputCallback callback)
{
    clientCallback = callback;

    //setting to glut the client's side func for special keys
    glutSpecialFunc(internalGlutSpecial);
}

void Eng::Base::setKeyboardCallback(void(*keyboardCallback)(int key))
{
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

    if (!reserved->displayCallback) return;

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

    switch (corner) {
    case Corners::TOP_LEFT:
    case Corners::BOTTOM_LEFT:
        x = padding;
        break;
    case Corners::TOP_RIGHT:
    case Corners::BOTTOM_RIGHT:
        x = w - textWidth;
        break;
    }

    switch (corner) {
    case Corners::BOTTOM_LEFT:
    case Corners::BOTTOM_RIGHT:
        y = padding;
        break;
    case Corners::TOP_LEFT:
    case Corners::TOP_RIGHT:
        y = h - textHeight - padding;
        break;
    }

    renderText(x, y, text);
}

void Eng::Base::renderText(float x, float y, const std::string& text)
{
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(ortho));

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(glm::mat4(1.0f)));

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(x, y);

    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glEnable(G_DEPTH_TEST);
}

void Eng::Base::setSceneRoot(Eng::Node* root)
{
    reserved->root = root;
}

Eng::Node* Eng::Base::getSceneRoot()
{
    return reserved->root;
}

Eng::List* Eng::Base::getSceneList()
{
    if (reserved == nullptr || reserved->sceneList == nullptr) {
        return nullptr;
    }
    return reserved->sceneList.get();
}

void Eng::Base::moveNodeTo(Eng::Node* node, glm::vec3 newPosition)
{
    if (node == nullptr) return;

    glm::mat4 currentMatrix = node->getMatrix();

    //need vec4 to allow putting directly into the fourth column
    currentMatrix[3] = glm::vec4(newPosition, 1.0f);
    node->setMatrix(currentMatrix);
}

void Eng::Base::moveNodeDelta(Eng::Node* node, glm::vec3 delta)
{
    if (node == nullptr) return;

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

void Eng::Base::rotateNode(Eng::Node* node, float degrees, glm::vec3 direction)
{
    if (node == nullptr) return;

    glm::mat4 currentMatrix = node->getMatrix();
    currentMatrix = glm::rotate(currentMatrix, glm::radians(degrees), direction);
    node->setMatrix(currentMatrix);
}

/**
 * @brief Renders shadows on a ground plane.
 * @param viewMatrix The view matrix of the camera.
 * @param groundNode The mesh of the ground.
 * @param offset The offset to apply to the shadow plane to avoid Z-fighting.
 */
void Eng::Base::engRenderShadows(const glm::mat4& viewMatrix, Eng::Mesh* groundNode, float offset)
{
    if (!reserved->sceneList || groundNode == nullptr) return;

    // 1. Calculate the height of the plane on which to project (e.g., the table or the floor)
    float groundY = groundNode->getWorldCoordinates()[3].y;

    // 2. Slightly raise the shadow rendering plane to avoid Z-fighting with the floor
    float shadowPlaneY = groundY + offset;

    // 3. Flattening matrix (Crushes everything to Y=0 and moves to the shadowPlaneY height)
    glm::mat4 shadowMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, shadowPlaneY, 0.0f))
        * glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, 0.0f, 1.0f));

    // 4. Activate shadow mode (black mesh)
    Eng::Mesh::shadowRenderMode = true;

    // 5. FILTERED CALL:
    //    We pass the combined matrix (View * Shadow)
    //    And we pass 'groundY' as the clipping level: it will only draw objects with Y > groundY
    reserved->sceneList->renderShadows(viewMatrix * shadowMatrix, groundY);

    // 6. Restore
    Eng::Mesh::shadowRenderMode = false;
    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
}
