
#ifndef MESH_H
#define MESH_H

#include "Node.h"
#include	"Vertex.h"
#include<string>
#include<vector> 

#include <GL/freeglut.h>


namespace mesh
{
	 class Mesh :public node::Node
	 {
		  public:
				//da capire come implementarlo
				void render() override; 
				/*
					 capire come fare in modo che venga disegnata la mesh, quindi capire he tipo di triangolo costruire etc. 
					 Chiedere al prof come poterlo implementare.
				*/
				~Mesh() = default;
				
		private:
			 
			 std::vector < vertex::Vertex > verticies;
	 };
}
#endif


