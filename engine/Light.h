#pragma once
#ifndef LIGHT_H
#define LIGHT_H

#include "Node.h"



namespace light
{
	class Light :public node::Node {
	public:
		Light(std::string name, Node* parent, glm::mat4 matrix, unsigned int lightNumber, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular);
		~Light() = default;

		void setAmbient(glm::vec4 ambient);
		void setDiffuse(glm::vec4 ambient);
		void setSpecular(glm::vec4 ambient);

		glm::vec4 getAmbient();
		glm::vec4 getDiffuse();
		glm::vec4 getSpecular();

		glm::vec4 getPosition() const;

		//virtual, so Light is abstract
		virtual void render(const glm::mat4 &worldMatrix) const override = 0;

	protected:
		void setW(float w);
		//uint to avoid having to include freeglut client-side
		unsigned int getLightEnum(unsigned int index) const;

		unsigned int getLightNumber() const;

		//TODO check che correctness of exposing this
		void setLightNumber(unsigned int nr);

	private:
		glm::vec4 position; //keep private
		glm::vec4 ambient;
		glm::vec4 diffuse;
		glm::vec4 specular;

		unsigned int lightNumber;
	};
}

#endif
