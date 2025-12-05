#ifndef DIRECTIONAL_H
#define DIRECTIONAL_H

	class  ENG_API Directional : public Eng::Light {
	public:
		Directional(std::string name, Node* parent, glm::mat4 matrix, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular, glm::vec3 direction);
		~Directional();
		void render(const glm::mat4 &worldMatrix) const override;

		void setDirection(glm::vec3 direction);
	};

#endif
