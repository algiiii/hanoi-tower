#include "engine.h"

#include <GL/freeglut.h>

Eng::Camera::Camera(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov) : Node(name, parent, matrix)
{
	 this->nearPlane = nearPlane; 
	 this->farPlane = farPlane; 
	 this->width = width; 
	 this->height =height;
	 this->fov = fov; 
}


void Eng::Camera::setNearPlane(float newNearPlane) {
	 nearPlane = newNearPlane;
}

void Eng::Camera::setFarPlane(float newFarPlane) {
	 farPlane = newFarPlane;
}

void Eng::Camera::setWidth(float newWidth) {
	width = newWidth;
}

void Eng::Camera::setHeight(float newHeight) {
	height = newHeight;
}

void Eng::Camera::setFov(float newFov) {
	fov = newFov;
}
	