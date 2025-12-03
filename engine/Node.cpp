#include"engine.h"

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

glm::mat4 Eng::Node::getWorldCoordinates()
{
	 glm::mat4 tmp; 
	
	 for (int i = getChildrenSize()-1; i >=0; --i)
	 {
		  tmp = children[i]->getMatrix() * children[i - 1]->getMatrix() * tmp;
	 }
	 return tmp;

}


//CHILDREN MANAGEMENT
unsigned int Eng::Node::getChildrenSize()
{
	 return children.size();
}

void Eng::Node::addChild(Node* newChild)
{
	 if (newChild != NULL)
		  children.push_back(newChild);

}

Eng::Node* Eng::Node::getChildByIndex(unsigned int index)
{	 
	 return children.at(index);
	 
}

Eng::Node* Eng::Node::getNodeByName(std::string name)
{	 
	 Node* tmp = NULL;
	
	 
	 for (int i = 0; i < (this->getChildrenSize() - 1); i++)
	 {
		  tmp = getChildByIndex(i);
		  if (tmp->getName() == name)
				return tmp;

	 }
}


Eng::Node* Eng::Node::getChildById(unsigned int  id)
{
	 Node* tmp = NULL;
	 for (int i = 0; i < (this->getChildrenSize() - 1); i++)
	 {
		  tmp = getChildByIndex(i);
		  if (tmp->getId() == id)
				return tmp;

	 }
}


void Eng::Node::removeChildByIndex(unsigned int index)
{
	 if (index >= 0 && index < this->getChildrenSize())
		  children.erase(children.begin() + index);

}


void Eng::Node::removeChildById(unsigned int id) {

	 children.erase(
		  std::remove_if(children.begin(), children.end(), [id](Node* n) {
				return n->getId() == id;
				}),
		  children.end()
	 );
}

std::vector<Eng::Node*> Eng::Node::getChildren()
{
	 return this->children;
}


//void ENG_API Node::render(const glm::mat4& worldMatrix) {   fare import!
void Eng::Node::render(const glm::mat4 &worldMatrix) const {
	glMatrixMode(GL_MODELVIEW);
	glLoadMatrixf(glm::value_ptr(worldMatrix));
}
