#ifndef SPOT_H
#define SPOT_H

#include "Light.h"

namespace spot
{
	class Spot : public light::Light {
	public:
		Spot(string name, Node* parent, glm::mat4 matrix, unsigned int lightNumber, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular, float cutoff, glm::vec3 direction);
		~Spot() = default;

		void setCutoff(float newCutoff);
		float getCutoff();
		glm::vec3 getDirection();
		void setDirection(glm::vec3 newDir);

		virtual void render(const glm::mat4 &worldMatrix) const override;
	private:
		float cutoff;

		glm::vec3 direction;

		float cutoffChecker(float cutoff);
	};
}

#endif
