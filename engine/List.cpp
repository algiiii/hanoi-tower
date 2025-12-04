#include "engine.h"

#include <GL/freeglut.h>


Eng::List::List(std::string name) :  Object(name)
{

}
void Eng::List::increaseLightNumber()
{
	 this->numberLights++; 
}

void Eng::List::pass(Node* node, glm::mat4 M) {
	// Update current transformation:
	M = M * node->getMatrix();
	// Append this node to the list:
	Instance inst{};
	inst.nodePtr = node;
	inst.nodeWorldMatrix = M;
	this->instances.push_back(inst);
	// Recursively pass all child nodes:

	if (dynamic_cast<Eng::Light*>(node) != nullptr) {
		increaseLightNumber();
		this->instances.insert(this->instances.begin(), inst);
	}
	else {
		 this->instances.push_back(inst);
	}

	for (auto& childNode : node->getChildren()){
		this->pass(childNode, M);
	}
}

void Eng::List::render(const glm::mat4 &C) const {
	// Make sure the list is sorted at this point…

	for (auto& inst : this->instances)
	{
		glm::mat4 modelview = C * inst.nodeWorldMatrix;
		inst.nodePtr->render(modelview);
	}
}
