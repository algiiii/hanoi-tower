#pragma once

#include "Node.h"

// FreeGLUT:   
#include <GL/freeglut.h>


namespace light
{
	class Light :public node::Node {
	public:
		Light(unsigned int lightNumber);
		~Light() = default;

		void setAmbient(glm::vec4 ambient);
		void setDiffuse(glm::vec4 ambient);
		void setSpecular(glm::vec4 ambient);

		glm::vec4 getAmbient();
		glm::vec4 getDiffuse();
		glm::vec4 getSpecular();

		//virtual, so Light is abstract
		virtual void render(const glm::mat4 &worldMatrix) const override = 0;


	private:
		unsigned int lightNumber;
		glm::vec4 position; //keep private
		glm::vec4 ambient;
		glm::vec4 diffuse;
		glm::vec4 specular;
	};
}
