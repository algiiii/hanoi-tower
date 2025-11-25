#include "Perspective.h"
#include <GL/freeglut.h>

Perspective::Perspective(float nearPlane, float farPlane, float width, float height, float fov) {
	 setNearPlane(nearPlane);
	 setFarPlane(farPlane);
	 setWidth(width);
	 setHeight(height);
	 setFov(fov);
}

void Perspective::render() {
	glm::mat4 perspectiveMatrix = glm::perspective(glm::radians(fov), width / height, nearPlane, farPlane);
	glLoadMatrixf(glm::value_ptr(perspectiveMatrix));
}