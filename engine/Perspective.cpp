#include "engine.h"


#include <GL/freeglut.h>

Eng::Perspective::Perspective(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov):Camera(name,parent,matrix,nearPlane,farPlane,width,height,fov){

}

glm::mat4 Eng::Perspective::getProjectionMatrix() const {
	// Evitiamo divisioni per zero
	float aspectRatio = (height != 0.0f) ? width / height : 1.0f;

	return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

void Eng::Perspective::render(const glm::mat4 &worldMatrix) const {
	Node::render(worldMatrix);
	/*
	glm::mat4 perspectiveMatrix = glm::perspective(glm::radians(fov), width / height, nearPlane, farPlane);
	glMatrixMode(GL_PROJECTION);
	glLoadMatrixf(glm::value_ptr(perspectiveMatrix));
	*/
}

void ENG_API Eng::Perspective::apply() const
{
	// 1. Proiezione
	glMatrixMode(GL_PROJECTION);
	glLoadMatrixf(glm::value_ptr(this->getProjectionMatrix()));

	// 2. Vista (ModelView)
	glMatrixMode(GL_MODELVIEW);
	// Nota: inverse(WorldCoordinates) perché se la camera va avanti, il mondo va indietro
	glm::mat4 viewMatrix = glm::inverse(this->getWorldCoordinates());
	glLoadMatrixf(glm::value_ptr(viewMatrix));
}