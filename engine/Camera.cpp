#include "Camera.h"

void Camera::setNearPlane(float newNearPlane) {
	 nearPlane = newNearPlane;
}

void Camera::setFarPlane(float newFarPlane) {
	 farPlane = newFarPlane;
}

void Camera::setWidth(float newWidth) {
	width = newWidth;
}

void Camera::setHeight(float newHeight) {
	height = newHeight;
}

void Camera::setFov(float newFov) {
	fov = newFov;
}
	