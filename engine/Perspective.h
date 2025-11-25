#pragma once
#include "Camera.h"

class Perspective : public Camera
{
	public:
		Perspective(float nearPlane, float farPlane, float width, float height, float fov);
		void render(const glm::mat4 &worldMatrix) const override;
};