#pragma once


class ENG_API List : public Eng::Object {
	struct Instance {
		Node* nodePtr;
		glm::mat4 nodeWorldMatrix;
	};
	public:
		
		 List(std::string name);
		 void increaseLightNumber(); 
		 void pass(Node* node, glm::mat4 M);
		void render(const glm::mat4 &C) const override;

		void emptyList();

private:
	 std::vector<Instance> instances;
	 unsigned int numberLights; 


};

