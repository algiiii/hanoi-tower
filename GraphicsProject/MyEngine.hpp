#ifndef MYENGINE_HPP
#define MYENGINE_HPP

// GLM:   
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// FreeGLUT:   
#include <GL/freeglut.h>

// C/C++:
#include <iostream>  
#include <cstdlib>
#include <cstdbool>
#include <string>

// Globals
int windowId;
bool isEngineRunning = false;

class MyEngine {
private:
	MyEngine() {}

public:
	static void init(std::string windowName, int heigth, int width, int argc, char** argv);

	static void setDisplayCallback(void (*)());

	static void setReshapeCallback(void (*)(int, int));

	static void setKeyboardCallback(void(*)(unsigned char, int, int));

	static void setSpecialCallback(void (*)(int, int, int));

	static void setIdleCallback(void (*)());

	static bool isRunning();

	static void setBackgroundColor(float r, float g, float b, float a);

	static void clearWindow();

	static void swapBuffers();

	static void free();
};
#endif