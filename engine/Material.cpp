#include "Material.h"

using namespace material; 
void Material::setEmission(glm::vec4 newEmission) {
 
	 this->emission = newEmission;


}
void Material::setAmbient(glm::vec4 newAmbient) {
	 this->ambient = newAmbient;
}
void Material::setDiffuse(glm::vec4 newDiffuse) {

	 this->diffuse = newDiffuse;
}
void Material::setSpecular(glm::vec4 newSpecular) {

	 this->specular = newSpecular;
}
void Material::setShiness(float newShiness){
	 if (newShiness <= 0 || newShiness > 100)
	 {
		  this->shiness = 1;
		  return;
	 }
	 this->shiness = newShiness;

}
glm::vec4 Material::getEmission() {
	 return this->emission;
}
glm::vec4 Material::getAmbient() {
	 return this->ambient;
}
glm::vec4 Material::getDiffuse() {
	 return this->diffuse;

}
glm::vec4 Material::getSpecular()
{
	 return this->diffuse;
}

float Material::getShiness()
{
	 return this->shiness; 
}