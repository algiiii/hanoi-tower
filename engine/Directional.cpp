#include "engine.h"

#include <GL/freeglut.h>

//construtture da vedere

Eng::Directional::Directional(std::string name, Node* parent, glm::mat4 matrix, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular, glm::vec3 direction) : Light(name, parent, matrix, ambient, diffuse, specular) {
	//all setup already done
	//DIRECTIONAL -> W = 0
	this->setDirection(direction);
	setW(0.0f);
}

Eng::Directional::~Directional() {
	//qualcosa
}

void Eng::Directional::render(const glm::mat4& worldMatrix) const {
	Light::render(worldMatrix);
	//implementazione della luce direzionale

	unsigned int nr = getLightEnum(getLightNumber());
	glLightfv(nr, GL_POSITION, glm::value_ptr(getPosition()));
}

void Eng::Directional::setDirection(glm::vec3 direction) {
	Light::setPosition(direction);
}
