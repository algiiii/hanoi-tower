#pragma once
#include "Camera.h"

class Perspective : public Camera
{
	public:
		Perspective(float nearPlane, float farPlane, int width, int height, float fov);
		void render() override;
};