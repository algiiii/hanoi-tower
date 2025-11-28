#include "Light.h"

using namespace light;

inline GLenum getLightEnum(int index) {
	return static_cast<GLenum>(GL_LIGHT0 + index);
}

Light::Light(unsigned int nr) : lightNumber(nr) {
	//da valutare, perché facendo così ad ogni luce istanziata abilita la luce ??? 
	glEnable(GL_LIGHTING);

	glEnable(getLightEnum(nr));
}

void Light::setAmbient(glm::vec4 a) {
	this->ambient = a;
}
void Light::setDiffuse(glm::vec4 d) {
	this->diffuse = d;
}
void Light::setSpecular(glm::vec4 s) {
	this->specular = s;
}

glm::vec4 Light::getAmbient() {
	return this->ambient;
}
glm::vec4 Light::getDiffuse() {
	return this->diffuse;
}
glm::vec4 Light::getSpecular() {
	return this->specular;
}

