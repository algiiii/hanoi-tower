

// --- BLOCCO CRITICO PER FIXARE GLI ERRORI WINDOWS ---
#define WIN32_LEAN_AND_MEAN  // Esclude API Windows rare (come quelle che definiscono 'byte' in rpcndr.h)
#define NOMINMAX             // Evita conflitti con std::min e std::max
#include <GL/freeglut.h>     // Ora puoi includerlo in sicurezza
// ---------------------------------------------------

//dopo per far caricare prima la parte sopra
#include "engine.h"


#include <GL/freeglut.h>
/*
void Mesh::setMaterial(material::Material* newMaterial) {

	 this->material = newMaterial; 
}
material::Material* Mesh::getMaterial()
{
	 return this->material;
}

*/

Eng::Mesh::Mesh(std::string name, Node* parent, glm::mat4 matrix) :Node(name, parent, matrix)
{
}; 

void Eng::Mesh::setVertices(std::vector<Vertex> verticies) {
	this->verticies = verticies;
}


void Eng::Mesh::render(const glm::mat4& C) const {
	//Da implementare
}
