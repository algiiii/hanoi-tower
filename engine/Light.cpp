#include "engine.h"

#include <GL/freeglut.h>

unsigned int Eng::Light::getLightEnum(unsigned int index) const {
	return static_cast<GLenum>(GL_LIGHT0 + index);
}

Eng::Light::Light(std::string name, Node* parent, glm::mat4 matrix, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular) : Node(name, parent, matrix) {
	//da valutare, perché facendo così ad ogni luce istanziata abilita la luce ??? 
	this->ambient = ambient;
	this->diffuse = diffuse;
	this->specular = specular;

	this->position = glm::vec4(0, 0, 0, 0); //need to automatically set W in children
	
	glEnable(GL_LIGHTING);

	//this->lightNumber = lightNumber;

	//glEnable(getLightEnum(lightNumber));
}

void ENG_API Eng::Light::render(const glm::mat4& worldMatrix) const {
	// 1. Posiziona la luce (carica la matrice ModelView)
	Node::render(worldMatrix);

	// 2. Recupera l'indice OpenGL (GL_LIGHT0, GL_LIGHT1...)
	unsigned int nr = getLightEnum(lightNumber);
	glEnable(nr); // Accendiamola per sicurezza

	// 3. Imposta i parametri base comuni a TUTTE le luci
	glLightfv(nr, GL_POSITION, glm::value_ptr(position));
	glLightfv(nr, GL_AMBIENT, glm::value_ptr(ambient));
	glLightfv(nr, GL_DIFFUSE, glm::value_ptr(diffuse));
	glLightfv(nr, GL_SPECULAR, glm::value_ptr(specular));

	// 4. Imposta attenuazione di default (nessuna attenuazione)
	// Le figlie (come Omni) potranno sovrascriverla se vogliono
	glLightf(nr, GL_CONSTANT_ATTENUATION, 1.0f);
	glLightf(nr, GL_LINEAR_ATTENUATION, 0.0f);
	glLightf(nr, GL_QUADRATIC_ATTENUATION, 0.0f);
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

void Eng::Light::setPosition(glm::vec3 direction)
{
	//NECESSARY FOR DIRECTIONAL LIGHT
	float w = this->position.w;
	this->position = glm::vec4(direction.x, direction.y, direction.z, w);
}

unsigned int Eng::Light::getLightNumber() const {
	return this->lightNumber;
}

void Eng::Light::setLightNumber(unsigned int nr) {
	this->lightNumber = nr;
}



