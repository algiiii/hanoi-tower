#include "engine.h"


#include <GL/freeglut.h>


Eng::Omni::Omni(std::string name, Node* parent, glm::mat4 matrix, unsigned int lightNumber, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular) : Light(name, parent, matrix, lightNumber, ambient, diffuse, specular) {
	//all setup already done 
	//being OMNI, the W in position needs to be 1!
	setW(1.0f);

};

Eng::Omni::~Omni() {}
	//qualcosa

void Eng::Omni::render(const glm::mat4& worldMatrix) const {
	//da fare con render ricorsivo

	unsigned int nr = getLightEnum(getLightNumber());
	glLightfv(nr, GL_POSITION, glm::value_ptr(getPosition()));
	glLightfv(nr, GL_SPOT_CUTOFF, &cutoff);
}