#include "Omni.h"

using namespace omni;

Omni::Omni(unsigned int nr) : Light(nr) {
	//all setup already done 
};

Omni::~Omni() {
	//qualcosa

void Omni::render(const glm::mat4& worldMatrix) const {
	Node::render(worldMatrix);
	//implementazione della luce omnidirezionale
}