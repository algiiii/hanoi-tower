#pragma once

class  ENG_API Orthographic : public Eng::Camera
{
	public:
		Orthographic(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov);
		glm::mat4 getProjectionMatrix() const override;

		void render(const glm::mat4& worldMatrix) const override;

		void apply() const override;
};