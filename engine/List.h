#pragma once


class ENG_API List : public Eng::Object {
	
	public:

		struct Instance {
			Eng::Node* nodePtr;
			glm::mat4 nodeWorldMatrix;
		};
		
		 List(std::string name);
		 void increaseLightNumber(); 
		 void pass(Eng::Node* node, glm::mat4 M);
		void render(const glm::mat4 &C) const override;
		void renderShadows(const glm::mat4& C) const;
		void emptyList();

		Eng::Node* peek();

		void renderShadows(const glm::mat4& C, float minHeight) const;

private:
	 std::vector<Instance> instances;
	 unsigned int numberLights; 


};

