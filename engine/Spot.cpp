#include "engine.h"


#include <GL/freeglut.h>

Eng::Spot::Spot(std::string name, Node* parent, glm::mat4 matrix, unsigned int lightNumber, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular, float cutoff, glm::vec3 direction) : Light(name, parent, matrix, lightNumber, ambient, diffuse, specular) {
	//per ora setto un valore base, in future da valutare eccezioni
	this->cutoff = cutoffChecker(cutoff);
	setW(1.0f);

	this->direction = direction;
}

Eng::Spot::~Spot() {
	//do something
}

float Eng::Spot::cutoffChecker(float cutoff) {
	if (cutoff >= 0 && cutoff <= 90)
		return cutoff;
	else
		return 0;
}

void Eng::Spot::setCutoff(float cutoff) {
	this->cutoff = cutoffChecker(cutoff);
}

float Eng::Spot::getCutoff() {
	return this->cutoff;
}

glm::vec3 Eng::Spot::getDirection() {
	return this->direction;
}

void Eng::Spot::setDirection(glm::vec3 newDir) {
	this->direction = newDir;
}

void Eng::Spot::render(const glm::mat4& worldMatrix) const {
	Node::render(worldMatrix);
	//implementazione della luce spot

	unsigned int nr = getLightEnum(getLightNumber());
	glLightfv(nr, GL_POSITION, glm::value_ptr(getPosition()));
	glLightfv(nr, GL_SPOT_CUTOFF, &cutoff);
	glLightfv(nr, GL_SPOT_DIRECTION, glm::value_ptr(direction));
}