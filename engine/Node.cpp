#include"engine.h"

//for remove if
#include <algorithm>

#include <GL/freeglut.h>

Eng::Node::Node(std::string name, Node* parent, glm::mat4 matrix): Object(name)
{ 
	this->parent = parent;
	this->matrix = matrix; 
}
//DISTRUTTORE 
Eng::Node::~Node() {
	
	 for (Node* child : children) {
		  delete child;
	 }
	 children.clear();

}
//MATRIX MANAGEMENT
glm::mat4 Eng::Node::getMatrix() {
	 return this->matrix;
}
void Eng::Node::setMatrix(glm::mat4 newMatrix)
{
	 this->matrix = newMatrix;
}

//PARENT METHODS MANAGEMENT
Eng::Node* Eng::Node::getParent()
{
	 return this->parent;
}

void Eng::Node::setParent(Node* newParent)
{
	 this->parent = newParent;
}

// WORLD COORDINATES MATRIX  MANAGEMENT
void Eng::Node::setWorldCoordinates(glm::mat4 worldCoordsMatrix)
{
	 this->matrix = worldCoordsMatrix;
}

glm::mat4 Eng::Node::getWorldCoordinates() const
{
	if (this->parent != nullptr) {
		return this->parent->getWorldCoordinates() * this->matrix;
	}

	// Se non ho genitori (sono la radice), la mia world matrix è la mia local matrix
	return this->matrix;

}


//CHILDREN MANAGEMENT
unsigned int Eng::Node::getChildrenSize()
{
	 return children.size();
}

//If a NODE is given, correctly set that node as parent. Else, if nullptr, sets nullptr
void Eng::Node::addChild(Node* newChild)
{
	if (newChild != nullptr) {
		children.push_back(newChild);

		// IMPORTANTISSIMO: Dobbiamo dire al figlio chi è suo padre!
		// Altrimenti il figlio non potrà mai calcolare le WorldCoordinates.
		newChild->setParent(this);
	}

}

Eng::Node* Eng::Node::getChildByIndex(unsigned int index)
{	 
	 return children.at(index);
	 
}

Eng::Node* Eng::Node::getNodeByName(std::string name)
{
	// Scorro tutti i figli di questo nodo
	for (int i = 0; i < this->getChildrenSize(); i++)
	{
		Eng::Node* currentChild = getChildByIndex(i);

		// 1. Controllo se è il figlio corrente
		if (currentChild->getName() == name)
			return currentChild;

		// 2. Se non è lui, chiedo a LUI di cercare nei SUOI figli (Ricorsione)
		Eng::Node* foundInChild = currentChild->getNodeByName(name);

		// Se la ricerca nel sotto-ramo ha avuto successo, ritorno quel puntatore
		if (foundInChild != nullptr) {
			return foundInChild;
		}
	}

	// Se ho controllato tutti i figli e tutti i loro discendenti senza successo:
	return nullptr;
}


Eng::Node* Eng::Node::getChildById(unsigned int  id)
{
	 Node* tmp = NULL;
	 for (int i = 0; i < this->getChildrenSize(); i++)
	 {
		  tmp = getChildByIndex(i);
		  if (tmp->getId() == id)
				return tmp;

	 }
	 return nullptr;
}


void Eng::Node::removeChildByIndex(unsigned int index)
{
	if (index >= 0 && index < this->getChildrenSize()) {
		delete children.at(index); //also delete to allow deallocating
		children.erase(children.begin() + index);
	}
}


void Eng::Node::removeChildById(unsigned int id) {
	auto it = children.begin();
	while (it != children.end()) {
		if ((*it)->getId() == id) {
			delete* it; //also delete to allow deallocating
			it = children.erase(it);
		}
		else {
			++it;
		}
	}
}

std::vector<Eng::Node*> Eng::Node::getChildren()
{
	 return this->children;
}


void Eng::Node::render(const glm::mat4& worldMatrix) const {
	// 1. Carica la matrice di questo nodo per (eventuali) operazioni di rendering qui
	glMatrixMode(GL_MODELVIEW);
	glLoadMatrixf(glm::value_ptr(worldMatrix));
}
