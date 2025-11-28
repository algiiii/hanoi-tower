#include"Node.h"


using namespace std; 
using namespace node; 



Node::Node(string name, Node* parent, glm::mat4 matrix): Object(name)
{ 
	 this->parent = parent; 
	 this->matrix = matrix; 
}
//DISTRUTTORE 
Node::~Node() {
	
	 for (Node* child : children) {
		  delete child;
	 }
	 children.clear();

}
//MATRIX MANAGEMENT
glm::mat4 Node::getMatrix() {
	 return this->matrix;
}
void Node::setMatrix(glm::mat4 newMatrix)
{
	 this->matrix = newMatrix;
}

//PARENT METHODS MANAGEMENT
Node* Node::getParent()
{
	 return this->parent;
}

void Node::setParent(Node* newParent)
{
	 this->parent = newParent;
}

// WORLD COORDINATES MATRIX  MANAGEMENT
void Node::setWorldCoordinates(glm::mat4 worldCoordsMatrix)
{
	 this->matrix = worldCoordsMatrix;
}

glm::mat4 Node::getWorldCoordinates()
{
	 glm::mat4 tmp; 
	
	 for (int i = getChildrenSize()-1; i >=0; --i)
	 {
		  tmp = children[i]->getMatrix() * children[i - 1]->getMatrix() * tmp;
	 }
	 return tmp;

}


//CHILDREN MANAGEMENT
unsigned int Node::getChildrenSize()
{
	 return children.size();
}

void Node::addChild(Node* newChild)
{
	 if (newChild != NULL)
		  children.push_back(newChild);

}

Node* Node::getChildByIndex(unsigned int index)
{	 
	 return children.at(index);
	 
}

Node* Node::getNodeByName(std::string name)
{	 
	 Node* tmp = NULL;
	
	 
	 for (int i = 0; i < (this->getChildrenSize() - 1); i++)
	 {
		  tmp = getChildByIndex(i);
		  if (tmp->getName() == name)
				return tmp;

	 }
}


Node* Node::getChildById(unsigned int  id)
{
	 Node* tmp = NULL;
	 for (int i = 0; i < (this->getChildrenSize() - 1); i++)
	 {
		  tmp = getChildByIndex(i);
		  if (tmp->getId() == id)
				return tmp;

	 }
}


void Node::removeChildByIndex(unsigned int index)
{
	 if (index >= 0 && index < this->getChildrenSize())
		  children.erase(children.begin() + index);

}


void Node::removeChildById(unsigned int id) {

	 children.erase(
		  std::remove_if(children.begin(), children.end(), [id](Node* n) {
				return n->getId() == id;
				}),
		  children.end()
	 );
}

vector<Node*> Node::getChildren()
{
	 return this->children;
}


//void ENG_API Node::render(const glm::mat4& worldMatrix) {   fare import!
void Node::render(const glm::mat4 &worldMatrix) const {
	glMatrixMode(GL_MODELVIEW);
	glLoadMatrixf(glm::value_ptr(worldMatrix));
}
