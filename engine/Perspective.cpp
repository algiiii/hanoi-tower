#include "Perspective.h"
#include <GL/freeglut.h>

Perspective::Perspective(float nearPlane, float farPlane, float width, float height, float fov) {
	 setNearPlane(nearPlane);
	 setFarPlane(farPlane);
	 setWidth(width);
	 setHeight(height);
	 setFov(fov);
}

void Perspective::render(const glm::mat4 &worldMatrix) const {
	Node::render(worldMatrix);
	glm::mat4 perspectiveMatrix = glm::perspective(glm::radians(fov), width / height, nearPlane, farPlane);
	glMatrixMode(GL_PROJECTION);
	glLoadMatrixf(glm::value_ptr(perspectiveMatrix));
}