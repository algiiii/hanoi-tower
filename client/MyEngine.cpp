#include "MyEngine.hpp"

void MyEngine::init(std::string windowName, int heigth, int width, int argc, char** argv) {
	std::cout << "--Creating window: " << windowName << "--" << std::endl;


    // Init context:
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowPosition(heigth, width);

    // FreeGLUT can parse command-line params, in case:
    glutInit(&argc, argv);

    // Set some optional flags:
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    // Create the window with a specific title:   
    windowId = glutCreateWindow("FreeGLUT advanced example");

    glEnable(GL_DEPTH_TEST);

    isEngineRunning = true;
    //Now the window is ready to be used!
}

void MyEngine::setDisplayCallback(void (*funcPtr)()) {
    glutDisplayFunc(funcPtr);
}

void MyEngine::setReshapeCallback(void (*funcPtr)(int, int)) {
    glutReshapeFunc(funcPtr);
}

void MyEngine::setKeyboardCallback(void(*funcPtr)(unsigned char, int, int)) {
    glutKeyboardFunc(funcPtr);
}

void MyEngine::setSpecialCallback(void (*funcPtr)(int, int, int)) {
    glutSpecialFunc(funcPtr);
}

void MyEngine::setIdleCallback(void (*funcPtr)()) {
    glutIdleFunc(funcPtr);
}

bool MyEngine::isRunning() {
    return isRunning;
}

void MyEngine::setBackgroundColor(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
}

void MyEngine::clearWindow() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void MyEngine::swapBuffers() {
    glutSwapBuffers();
}

void MyEngine::free() {
    //something
}