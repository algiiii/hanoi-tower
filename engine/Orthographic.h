#pragma once
#include "Camera.h"

class Orthographic : public Camera
{
	public:
		Orthographic(float nearPlane, float farPlane, int width, int height, float fov);
		void render() override;

	private:
		float zoomFactor = 1.0f;
};