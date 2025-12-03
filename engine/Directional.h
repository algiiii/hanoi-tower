#ifndef DIRECTIONAL_H
#define DIRECTIONAL_H

#include "Light.h"

namespace directional
{
	class Directional : public light::Light {
	public:
		Directional(std::string name, Node* parent, glm::mat4 matrix, unsigned int lightNumber, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular);
		~Directional();
		void render(const glm::mat4 &worldMatrix) const override;
	};
}

#endif
