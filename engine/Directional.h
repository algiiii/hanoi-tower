#ifndef DIRECTIONAL_H
#define DIRECTIONAL_H

#include "Light.h"

namespace directional
{
	class Directional : public light::Light {
	public:
		Directional(unsigned int nr) : Light(nr) {};
		~Directional() = default;
		void render(const glm::mat4 &worldMatrix) const override;
	};
}

#endif
