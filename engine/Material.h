#pragma once
#include "Object.h"
#include "Texture.h"
#include<vector>
// INCLUDE GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//INClude freeglut
#include <GL/freeglut.h>
#include <string>
namespace material
{
	 class Material : public obj::Object {


		  Material(std::string name, glm::vec4 emission, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular, float shiness); 
		  void setEmission(glm::vec4 newEmission);
		  void setAmbient(glm::vec4 newAmbient);
		  void setDiffuse(glm::vec4 newDiffuse);
		  void setSpecular(glm::vec4 newSpecular);
		  void setShiness(float newShiness);
		  void render(const glm::mat4& worldMatrix) const override;
		  glm::vec4 getEmission();
		  glm::vec4 getAmbient();
		  glm::vec4 getDiffuse();
		  glm::vec4 getSpecular();
		  float getShiness();
		  ~Material() = default;
	 
	 private: 
		  texture::Texture* texture;
		  glm::vec4 emission;
		  glm::vec4 ambient; 
		  glm::vec4 diffuse; 
		  glm::vec4 specular; 
		  //deve essere un valore da 1- 100
		  float shiness; 
	 };
}