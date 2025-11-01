#include "Vertex.h"
using namespace std;
using namespace vertex;

float Vertex::getX()
{
	 return this->x;
}
float Vertex::getY()
{
	 return this->y;
}
float Vertex::getZ()
{
	 return this->z;
}
void Vertex::setX(float newX)
{
	 this->x = newX;
}
void Vertex::setY(float newY)
{
	 this->y = newY;
}
void Vertex::setZ(float newZ)
{
	 this->z = newZ;
}
Vertex::~Vertex() {
	 
}