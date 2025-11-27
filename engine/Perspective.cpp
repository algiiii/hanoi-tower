#include "Perspective.h"
#include <GL/freeglut.h>

Perspective::Perspective(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov):Camera(name,parent,matrix,nearPlane,farPlane,width,height,fov){

}

void Perspective::render(const glm::mat4 &worldMatrix) const {
	Node::render(worldMatrix);
	glm::mat4 perspectiveMatrix = glm::perspective(glm::radians(fov), width / height, nearPlane, farPlane);
	glMatrixMode(GL_PROJECTION);
	glLoadMatrixf(glm::value_ptr(perspectiveMatrix));
}