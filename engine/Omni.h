#ifndef OMNI_H
#define OMNI_H

#include "Light.h"

namespace omni
{
	class Omni : public light::Light {
	public:
		Omni(string name, Node* parent, glm::mat4 matrix, unsigned int lightNumber, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular);
		~Omni() = default;
		virtual void render(const glm::mat4 &worldMatrix) const override;

	private:
		float cutoff = 180.0f; //hardcoded as it should
	};
}

#endif
