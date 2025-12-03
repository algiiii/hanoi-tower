#include "engine.h"


#include <GL/freeglut.h>


Eng::Orthographic::Orthographic(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov):Camera(name,parent,matrix,nearPlane,farPlane,width,height,fov){
	 
}

void Eng::Orthographic::render(const glm::mat4 &worldMatrix) const {
	Node::render(worldMatrix);
	glm::mat4 orthoMatrix = glm::ortho(-width/2, width/2, -height/2, height/2, nearPlane, farPlane);
	glMatrixMode(GL_PROJECTION);
	glLoadMatrixf(glm::value_ptr(orthoMatrix));
}