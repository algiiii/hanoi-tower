#pragma once 


/**
 * @brief An abstract camera node in the scene graph.
 */
class  ENG_API Camera: public Eng::Node
{
public:
    /**
     * @brief Constructs a new Camera object.
     * @param name The name of the camera.
     * @param parent The parent node of the camera.
     * @param matrix The transformation matrix of the camera.
     * @param nearPlane The distance to the near clipping plane.
     * @param farPlane The distance to the far clipping plane.
     * @param width The width of the camera's view.
     * @param height The height of the camera's view.
     * @param fov The field of view of the camera.
     */
	 Camera(std::string name, Node* parent, glm::mat4 matrix, float nearPlane, float farPlane, float width, float height, float fov);
    /**
     * @brief Sets the distance to the near clipping plane.
     * @param newNearPlane The new distance to the near clipping plane.
     */
	void setNearPlane(float newNearPlane);
    /**
     * @brief Sets the distance to the far clipping plane.
     * @param newFarPlane The new distance to the far clipping plane.
     */
	void setFarPlane(float newFarPlane);
    /**
     * @brief Sets the width of the camera's view.
     * @param newWidth The new width of the camera's view.
     */
	void setWidth(float newWidth);
    /**
     * @brief Sets the height of the camera's view.
     * @param newHeight The new height of the camera's view.
     */
	void setHeight(float newHeight);
    /**
     * @brief Sets the field of view of the camera.
     * @param newFov The new field of view of the camera.
     */
	void setFov(float newFov);
    /**
     * @brief Destroys the Camera object.
     */
	virtual ~Camera() = default;
    /**
     * @brief Renders the camera.
     * @param worldMatrix The world matrix to apply to the camera.
     */
	virtual void render(const glm::mat4 &worldMatrix) const override = 0;

    /**
     * @brief Gets the projection matrix of the camera.
     * @return The projection matrix of the camera.
     */
	virtual glm::mat4 getProjectionMatrix() const = 0;

    /**
     * @brief Applies the camera's projection matrix.
     */
	virtual void apply() const = 0;

protected:
    /** @brief The distance to the near clipping plane. */
	float nearPlane;
    /** @brief The distance to the far clipping plane. */
	float farPlane;
    /** @brief The width of the camera's view. */
	float width;
    /** @brief The height of the camera's view. */
	float height;
    /** @brief The field of view of the camera. */
	float fov;
};