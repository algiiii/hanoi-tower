
#pragma once
#include "Node.h"
#include<vector> 
#include<string>

//#include <GL/freeglut.h>



namespace mesh
{
	 class Mesh :public node::Node
	 {
		  public:
				Mesh(std::string name, Node* parent, glm::mat4 matrix);



				struct Vertex {
					 glm::vec3 vertex; 
					 glm::vec3 normal;
				};



				//da capire come implementarlo
				void render(const glm::mat4 &worldMatrix) const override;
				/*
					 capire come fare in modo che venga disegnata la mesh, quindi capire he tipo di triangolo costruire etc. 
					 Chiedere al prof come poterlo implementare.
				*/
				~Mesh() = default;
				
		private:
			 
			 std::vector <Vertex > verticies;
	 };
}


