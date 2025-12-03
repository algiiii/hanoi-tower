#include "Directional.h"

// FreeGLUT:   
#include <GL/freeglut.h>

using namespace directional;

//construtture da vedere

Directional::Directional(std::string name, Node* parent, glm::mat4 matrix, unsigned int lightNumber, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular) : Light(name, parent, matrix, lightNumber, ambient, diffuse, specular) {
	//all setup already done
	//DIRECTIONAL -> W = 0
	setW(0.0f);
}

Directional::~Directional() {
	//qualcosa
}

void Directional::render(const glm::mat4& worldMatrix) const {
	Node::render(worldMatrix);
	//implementazione della luce direzionale

	unsigned int nr = getLightEnum(getLightNumber());
	glLightfv(nr, GL_POSITION, glm::value_ptr(getPosition()));
}
