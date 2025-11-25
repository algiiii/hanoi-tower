#include "Orthographic.h"
#include <GL/freeglut.h>

Orthographic::Orthographic(float nearPlane, float farPlane, float width, float height, float fov) {
	 setNearPlane(nearPlane);
	 setFarPlane(farPlane);
	 setWidth(width);
	 setHeight(height);
	 setFov(fov);
}

void Orthographic::render(const glm::mat4 &worldMatrix) const {
	Node::render(worldMatrix);
	glm::mat4 orthoMatrix = glm::ortho(-width/2, width/2, -height/2, height/2, nearPlane, farPlane);
	glMatrixMode(GL_PROJECTION);
	glLoadMatrixf(glm::value_ptr(orthoMatrix));
}