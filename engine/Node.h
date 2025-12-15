
#pragma once

/**
 * @brief A node in the scene graph.
 */
class ENG_API Node :public Eng::Object{
public:
    /**
     * @brief Constructs a new Node object.
     * @param name The name of the node.
     * @param parent The parent node of the node.
     * @param matrix The transformation matrix of the node.
     */
	Node(std::string name,Node* parent, glm::mat4 matrix);
    /**
     * @brief Sets the transformation matrix of the node.
     * @param newMatrix The new transformation matrix of the node.
     */
	void setMatrix(glm::mat4 newMatrix);
    /**
     * @brief Destroys the Node object.
     */
	~Node();
    /**
     * @brief Gets the parent node of the node.
     * @return The parent node of the node.
     */
	Node* getParent();
    /**
     * @brief Sets the parent node of the node.
     * @param newParent The new parent node of the node.
     */
	void setParent(Node* newParent);

    /**
     * @brief Gets the children of the node.
     * @return The children of the node.
     */
	std::vector<Node*> getChildren();

    /**
     * @brief Gets the number of children of the node.
     * @return The number of children of the node.
     */
	unsigned int getChildrenSize();

    /**
     * @brief Adds a child to the node.
     * @param newChild The new child to add to the node.
     */
	void addChild(Node* newChild);
    /**
     * @brief Removes a child from the node by its index.
     * @param index The index of the child to remove.
     */
	void removeChildByIndex(unsigned int index);
    /**
     * @brief Removes a child from the node by its id.
     * @param id The id of the child to remove.
     */
	void removeChildById(unsigned int id);

    /**
     * @brief Gets the world coordinates of the node.
     * @return The world coordinates of the node.
     */
	glm::mat4 getWorldCoordinates() const;
    /**
     * @brief Sets the world coordinates of the node.
     * @param worldCoordsMatrix The new world coordinates of the node.
     */
	void setWorldCoordinates(glm::mat4 worldCoordsMatrix);

    /**
     * @brief Gets the transformation matrix of the node.
     * @return The transformation matrix of the node.
     */
	glm::mat4 getMatrix();

    /**
     * @brief Gets a node by its name.
     * @param name The name of the node to get.
     * @return The node with the given name.
     */
	Node* getNodeByName(std::string name);
    /**
     * @brief Gets a child of the node by its index.
     * @param index The index of the child to get.
     * @return The child with the given index.
     */
	Node* getChildByIndex(unsigned int index);
    /**
     * @brief Gets a child of the node by its id.
     * @param id The id of the child to get.
     * @return The child with the given id.
     */
	Node* getChildById(unsigned int  id);

    /**
     * @brief Renders the node.
     * @param worldMatrix The world matrix to apply to the node.
     */
	void render(const glm::mat4 &worldMatrix) const override;
    /**
     * @brief Renders the shadow of the node.
     * @param worldMatrix The world matrix to apply to the node.
     */
	void renderShadow(const glm::mat4& worldMatrix) const;

private:
    /** @brief The transformation matrix of the node. */
	glm::mat4 matrix;
    /** @brief The children of the node. */
	std::vector<Node*> children;
    /** @brief The parent node of the node. */
	Node* parent;
};
