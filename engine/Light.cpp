#include "engine.h"

#include <GL/freeglut.h>

unsigned int Eng::Light::getLightEnum(unsigned int index) const {
	return static_cast<GLenum>(GL_LIGHT0 + index);
}

Eng::Light::Light(std::string name, Node* parent, glm::mat4 matrix, unsigned int lightNumber, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular) : Node(name, parent, matrix) {
	//da valutare, perché facendo così ad ogni luce istanziata abilita la luce ??? 
	this->ambient = ambient;
	this->diffuse = diffuse;
	this->specular = specular;

	this->position = glm::vec4(0, 0, 0, 0); //need to automatically set W in children
	
	glEnable(GL_LIGHTING);

	this->lightNumber = lightNumber;

	glEnable(getLightEnum(lightNumber));
}

void Eng::Light::setAmbient(glm::vec4 a) {
	this->ambient = a;
}
void Eng::Light::setDiffuse(glm::vec4 d) {
	this->diffuse = d;
}
void Eng::Light::setSpecular(glm::vec4 s) {
	this->specular = s;
}

glm::vec4 Eng::Light::getAmbient() {
	return this->ambient;
}
glm::vec4 Eng::Light::getDiffuse() {
	return this->diffuse;
}
glm::vec4 Eng::Light::getSpecular() {
	return this->specular;
}

void Eng::Light::setW(float w) {
	this->position.w = w;
}

glm::vec4 Eng::Light::getPosition() const {
	return this->position;
}



unsigned int Eng::Light::getLightNumber() const {
	return this->lightNumber;
}

void Eng::Light::setLightNumber(unsigned int nr) {
	this->lightNumber = nr;
}

