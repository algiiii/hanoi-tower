#pragma once
#include "Camera.h"

class Perspective : public Camera
{
	public:
		Perspective(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov);
		void render(const glm::mat4 &worldMatrix) const override;
};