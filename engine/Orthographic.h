#pragma once
#include "Camera.h"
#include<string>

#include <GL/freeglut.h>
class Orthographic : public Camera
{
	public:
		Orthographic(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov);
		void render(const glm::mat4 &worldMatrix) const override;

	private:
		float zoomFactor = 1.0f;
};