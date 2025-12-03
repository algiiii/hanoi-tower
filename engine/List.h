#pragma once
#include "Object.h"
#include "Node.h"
#include <glm/glm.hpp>

using namespace node;
using namespace obj;

class List : public Object {
	struct Instance {
		Node* nodePtr;
		glm::mat4 nodeWorldMatrix;
	};
	public:
		
		 List(std::string name);
		 void increaseLightNumber(); 
		 void pass(Node* node, glm::mat4 M);
		void render(const glm::mat4 &C) const override;


private:
	 std::vector<Instance> instances;
	 unsigned int numberLights; 


};

