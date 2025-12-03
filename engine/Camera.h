#pragma once 


class  ENG_API Camera: public Eng::Node
{
public:
	 Camera(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov); 
	void setNearPlane(float newNearPlane);
	void setFarPlane(float newFarPlane);  
	void setWidth(float newWidth);
	void setHeight(float newHeight);
	void setFov(float newFov);
	virtual ~Camera() = default;
	virtual void render(const glm::mat4 &worldMatrix) const override = 0;

protected: 
	float nearPlane;
	float farPlane;
	float width;
	float height;
	float fov;
};