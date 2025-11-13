
#include "Camera.h"
using namespace std;
using namespace camera;
glm::mat4 Camera::getProjection()
{
	 return this->projection;

}
void Camera::setProjection(glm::mat4 newProjection)
{
	 this->projection = newProjection;
}