#pragma once

class ENG_API Mesh : public Eng::Node
{
	public:
		Mesh(std::string name, Node* parent, glm::mat4 matrix);

		struct Vertex {
				glm::vec3 vertex; 
				glm::vec3 normal;
				glm::vec2 texCoords;
		};

		void render(const glm::mat4 &worldMatrix) const override;
		~Mesh() = default;

		void setVertices(std::vector<Vertex> vertices);

		void setMaterial(Eng::Material* material);

		Eng::Material* getMaterial();

		static bool shadowRenderMode;

		float getMaximumHeight() const;
				
private:
		std::vector<Vertex> vertices;

		Eng::Material* material;
};



