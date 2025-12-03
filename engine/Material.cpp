#include "Material.h"

//INClude freeglut
#include <GL/freeglut.h>

using namespace material; 


Material::Material(std::string name, glm::vec4 emission, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular, float shiness):Object(name)
{
	 this->emission = emission; 
	 this->ambient = ambient; 
	 this->diffuse = diffuse; 
	 this->specular = specular; 
	 this->shiness = shiness; 
}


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
void Material::render(const glm::mat4& worldMatrix) const
{
	 /*capire se è giusto teoricamente dovrebbe essere corretto*/
	 glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(this->emission));
	 glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(this->ambient));
	 glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(this->diffuse));
	 glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(this->specular));
	 glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, this->shiness);
}
