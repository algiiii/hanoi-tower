#include "Mesh.h"
//using namespace material;
using namespace mesh;
/*
void Mesh::setMaterial(material::Material* newMaterial) {

	 this->material = newMaterial; 
}
material::Material* Mesh::getMaterial()
{
	 return this->material;
}

*/

Mesh::Mesh(std::string name, Node* parent, glm::mat4 matrix) :Node(name, parent, matrix)
{
}; 


void Mesh::render(const glm::mat4& C) const {
	//Da implementare
}
