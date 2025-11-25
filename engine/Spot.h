#ifndef SPOT_H
#define SPOT_H

#include "Light.h"

namespace spot
{
	class Spot : public light::Light {
	public:
		Spot(unsigned int nr, float cutoff = 90.0f) : Light(nr) {};
		~Spot() = default;

		void setCutoff(float newCutoff);
		float getCutoff();

		void render(const glm::mat4 &worldMatrix) const override;
	private:
		float cutoff;

		float cutoffChecker(float cutoff);
	};
}

#endif
