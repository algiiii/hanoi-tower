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
	// Recursively pass all child nodes:

	Eng::Light* lightNode = dynamic_cast<Eng::Light*>(node);

	if (lightNode != nullptr) {
		if (this->numberLights < 8) {

			lightNode->setLightNumber(this->numberLights);
			increaseLightNumber();
			this->instances.insert(this->instances.begin(), inst);
		}
	}
	else {
		 this->instances.push_back(inst);
	}

    for (auto& childNode : node->getChildren())
    {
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

void Eng::List::renderShadows(const glm::mat4& C, float minHeight) const {
	for (auto& inst : this->instances)
	{
		// 1. Recuperiamo l'altezza globale dell'oggetto (colonna 3, riga 1 della matrice)
		float objY = inst.nodeWorldMatrix[3].y;

		// 2. Filtro: Disegniamo SOLO se l'oggetto è SOPRA il livello dell'ombra.
		//    Usiamo un piccolo offset (+0.1f) per escludere il pavimento stesso ed evitare
		//    che si auto-proietti l'ombra addosso creando l'artefatto nero.
		if (objY > minHeight + 0.1f)
		{
			glm::mat4 modelview = C * inst.nodeWorldMatrix;
			inst.nodePtr->render(modelview);
		}
	}
}

Eng::Node* Eng::List::peek()
{
	return this->instances.front().nodePtr;
}

void Eng::List::emptyList()
{
    this->instances.clear();
    this->numberLights = 0;
}
