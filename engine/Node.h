
#pragma once

#include "Object.h"

#include<string>
#include<vector>
//include delle funzioni per GLM

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GL/freeglut.h>

namespace node
{

	 class Node :public obj::Object{
	 public: 
		  Node(std::string name,Node* parent, glm::mat4 matrix);
		  void setMatrix(glm::mat4 newMatrix);
		  ~Node();
		  Node* getParent();
		  void setParent(Node* newParent);

		  std::vector<Node*> getChildren();

		  unsigned int getChildrenSize();

		  void addChild(Node* newChild);
		  void removeChildByIndex(unsigned int index);
		  void removeChildById(unsigned int id);

		  glm::mat4 getWorldCoordinates();
		  void setWorldCoordinates(glm::mat4 worldCoordsMatrix);

		  glm::mat4 getMatrix();

		  Node* getNodeByName(std::string name);
		  Node* getChildByIndex(unsigned int index);
		  Node* getChildById(unsigned int  id);

		  void render(const glm::mat4 &worldMatrix) const override;

	 private: 
		  glm::mat4 matrix; 
		  std::vector<Node*> children;
		  Node* parent; 
	 };
}