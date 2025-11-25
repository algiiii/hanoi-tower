#pragma once
#include "Camera.h"

class Orthographic : public Camera
{
	public:
		Orthographic(float nearPlane, float farPlane, float width, float height, float fov);
		void render(const glm::mat4 &worldMatrix) const override;

	private:
		float zoomFactor = 1.0f;
};