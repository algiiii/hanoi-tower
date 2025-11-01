
#ifndef CAMERA_H
#define CAMERA_H
#include "Node.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


#include<vector>
namespace camera
{
	 class Camera: public node::Node
	 {
	 public:
		  glm::mat4 getProjection();
		  void setProjection(glm::mat4 newProjection);
		  ~Camera() = default;
		  // da capire come implementarlo
		  void render() override; 

	 private: 
		  glm::mat4 projection;
		  float nearPlane;
		  float farPlane;

	 };



}
#endif