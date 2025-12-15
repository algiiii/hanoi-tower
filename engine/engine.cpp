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

#ifdef _WINDOWS
#include <windows.h>
#endif

#include <GL/freeglut.h>

// needed to be able to initialize ONE TIME
#include <FreeImage.h>

/////////////////////////////
// DLL LOAD DEBUG (WINDOWS)//
/////////////////////////////
#ifdef _WINDOWS
// MUST be outside namespace Eng
BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        OutputDebugStringA("[engine.dll] LOADED into process\n");
    }
    return TRUE;
}
#endif

// global vars
int windowId;

glm::mat4 perspective;
glm::mat4 ortho;

// global variable for client callback
static Eng::InputCallback clientCallback = nullptr;
static void (*clientKeyboardCallback)(int key) = nullptr;

/////////////////////////
// RESERVED STRUCTURES //
/////////////////////////

/**
 * @brief Base class reserved structure (using PIMPL/Bridge design pattern).
 */
struct Eng::Base::Reserved
{
    // FPS Variables
    bool showFrames = false;
    int frameCount;
    int lastTime;
    float fps;

    // flags
    bool initFlag;

    // display cb from client
    void (*displayCallback)();

    // keyboard cb from client
    void (*keyboardCallback)(int key);

    // vector containing all cameras
    std::vector<Eng::Camera*> cameraPool;

    // index to identify the current active camera in the cameraPool
    size_t activeCameraIndex;

    // list of all Nodes present in the scene
    std::unique_ptr<Eng::List> sceneList;

    // pointer to the root to start render from there
    Eng::Node* root;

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
        sceneList = std::make_unique<Eng::List>("Scene");
    }
};

////////////////////////
// BODY OF CLASS Base //
////////////////////////

Eng::Base::Base() : reserved(std::make_unique<Eng::Base::Reserved>())
{
#ifdef _DEBUG
    std::cout << "[+] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}

Eng::Base::~Base()
{
#ifdef _DEBUG
    std::cout << "[-] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}

Eng::Base ENG_API& Eng::Base::getInstance()
{
    static Base instance;
    return instance;
}

void Eng::Base::setDisplayCallback(void (*callback)())
{
    reserved->displayCallback = callback;
}

void Eng::Base::engDisplayCallback()
{
    Eng::Base::getInstance().internalRenderLoop();
}

bool Eng::Base::init(int argc, char* argv[], const char* windowName)
{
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

void Eng::Base::run()
{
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

bool Eng::Base::free()
{
    if (!reserved->initFlag)
    {
        std::cout << "ERROR: engine not initialized" << std::endl;
        return false;
    }

    reserved->sceneList->emptyList();
    FreeImage_DeInitialise();

    std::cout << "[<] " << LIB_NAME << " deinitialized" << std::endl;
    reserved->initFlag = false;
    return true;
}

void Eng::Base::basicFreeglutInitialization(int argc, char* argv[], const char* windowName)
{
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
    reserved->sceneList->renderShadows(C);
}

static void internalGlutSpecial(int key, int x, int y)
{
    if (clientCallback == nullptr) return;

    Eng::SpecialKey engineKey = Eng::SpecialKey::UNKNOWN;

    switch (key) {
    case GLUT_KEY_UP:    engineKey = Eng::SpecialKey::UP;    break;
    case GLUT_KEY_DOWN:  engineKey = Eng::SpecialKey::DOWN;  break;
    case GLUT_KEY_LEFT:  engineKey = Eng::SpecialKey::LEFT;  break;
    case GLUT_KEY_RIGHT: engineKey = Eng::SpecialKey::RIGHT; break;
    }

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
    glutSpecialFunc(internalGlutSpecial);
}

void Eng::Base::setKeyboardCallback(void(*keyboardCallback)(int key))
{
    clientKeyboardCallback = keyboardCallback;
    reserved->keyboardCallback = keyboardCallback;
    glutKeyboardFunc(internalGlutKeyboard);
}

void Eng::Base::internalRenderLoop()
{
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

void Eng::Base::renderLabel(Eng::Corners corner, const std::string& text, float padding)
{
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
    glEnable(GL_DEPTH_TEST);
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
    currentMatrix[3] = glm::vec4(newPosition, 1.0f);
    node->setMatrix(currentMatrix);
}

void Eng::Base::moveNodeDelta(Eng::Node* node, glm::vec3 delta)
{
    if (node == nullptr) return;

    glm::mat4 currentMatrix = node->getMatrix();
    glm::vec3 currentPosition = glm::vec3(currentMatrix[3]);

    currentPosition += delta;
    currentMatrix[3] = glm::vec4(currentPosition, 1.0f);

    node->setMatrix(currentMatrix);
}

void Eng::Base::rotateNode(Eng::Node* node, float degrees, glm::vec3 direction)
{
    if (node == nullptr) return;

    glm::mat4 currentMatrix = node->getMatrix();
    currentMatrix = glm::rotate(currentMatrix, glm::radians(degrees), direction);
    node->setMatrix(currentMatrix);
}
