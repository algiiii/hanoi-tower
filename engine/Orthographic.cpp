#include "engine.h"


#include <GL/freeglut.h>


Eng::Orthographic::Orthographic(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov):Camera(name,parent,matrix,nearPlane,farPlane,width,height,fov){
	 
}

glm::mat4 Eng::Orthographic::getProjectionMatrix() const {
    // La camera ortografica definisce un volume a parallelepipedo.
    // Non usa FOV. Usa le dimensioni fisiche (o unità mondo) della finestra.
    
    float halfWidth = width / 2.0f;
    float halfHeight = height / 2.0f;

    // Sintassi: glm::ortho(left, right, bottom, top, zNear, zFar)
    return glm::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, nearPlane, farPlane);
}

void Eng::Orthographic::render(const glm::mat4 &worldMatrix) const {
	Node::render(worldMatrix);
}

void ENG_API Eng::Orthographic::apply() const
{
	// 1. Proiezione
	glMatrixMode(GL_PROJECTION);
	glLoadMatrixf(glm::value_ptr(this->getProjectionMatrix()));

	// 2. Vista (ModelView)
	glMatrixMode(GL_MODELVIEW);
	glm::mat4 viewMatrix = glm::inverse(this->getWorldCoordinates());
	glLoadMatrixf(glm::value_ptr(viewMatrix));
}