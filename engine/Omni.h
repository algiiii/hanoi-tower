#ifndef OMNI_H
#define OMNI_H


	class  ENG_API Omni : public Eng::Light {
	public:
		Omni(std::string name, Node* parent, glm::mat4 matrix, unsigned int lightNumber, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular);
		~Omni();
		virtual void render(const glm::mat4 &worldMatrix) const override;

	private:
		float cutoff = 180.0f; //hardcoded as it should
	};

#endif
