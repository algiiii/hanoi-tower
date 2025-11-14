#include "Mesh.h"

using namespace material; 
using namespace mesh;
void Mesh::setMaterial(material::Material* newMaterial) {

	 this->material = newMaterial; 
}
material::Material* Mesh::getMaterial()
{
	 return this->material;
}

void Material::render(){
}
