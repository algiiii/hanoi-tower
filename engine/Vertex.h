
#ifndef VERTEX_H
#define VERTEX_H
namespace vertex
{
	 class Vertex
	 {
	 public: 
		  float getX();
		  float getY();
		  float getZ();
		  void setX(float newX);
		  void setY(float newY);
		  void setZ(float newZ);
		  ~Vertex() = default;

	 private: 
		  float x; 
		  float y; 
		  float z; 
		  
	 };
}
#endif