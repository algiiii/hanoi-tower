#pragma once

	class ENG_API Light :public Eng::Node {
	public:
		Light(std::string name, Node* parent, glm::mat4 matrix, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular);
		~Light() = default;

		void setAmbient(glm::vec4 ambient);
		void setDiffuse(glm::vec4 ambient);
		void setSpecular(glm::vec4 ambient);
		
		glm::vec4 getAmbient();
		glm::vec4 getDiffuse();
		glm::vec4 getSpecular();

		glm::vec4 getPosition() const;

		//virtual, so Light is abstract
		virtual void render(const glm::mat4 &worldMatrix) const override;

		unsigned int getLightNumber() const;

		//TODO used by list to assign correct number
		void setLightNumber(unsigned int nr);

	protected:
		void setW(float w);
		//uint to avoid having to include freeglut client-side
		unsigned int getLightEnum(unsigned int index) const;

		void setPosition(glm::vec3 direction);

	private:
		glm::vec4 position; //keep private
		glm::vec4 ambient;
		glm::vec4 diffuse;
		glm::vec4 specular;

		unsigned int lightNumber;
	};

