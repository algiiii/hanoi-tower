#pragma once

class ENG_API Mesh : public Eng::Node
{
	public:
		Mesh(std::string name, Node* parent, glm::mat4 matrix);

		struct Vertex {
				glm::vec3 vertex; 
				glm::vec3 normal;
		};

		void render(const glm::mat4 &worldMatrix) const override;
		~Mesh() = default;

		void setVertices(std::vector<Vertex> vertices);
				
private:
		std::vector<Vertex> vertices;
};



