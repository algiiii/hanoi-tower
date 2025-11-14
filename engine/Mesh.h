
#ifndef MESH_H
#define MESH_H

#include "Node.h"
#include "Material.h"
#include<string>
#include<vector> 

#include <GL/freeglut.h>



namespace mesh
{
	 class Mesh :public node::Node
	 {
		  public:

				struct Vertex {
					 glm::vec3 vertex; 
					 glm::vec3 normal;
				};
 				void setMaterial(material::Material* newMaterial); 
				material::Material* getMaterial();

				//da capire come implementarlo
				void render() override; 
				/*
					 capire come fare in modo che venga disegnata la mesh, quindi capire he tipo di triangolo costruire etc. 
					 Chiedere al prof come poterlo implementare.
				*/
				~Mesh() = default;
				
		private:
			 
			 std::vector <Vertex > verticies;
			 material::Material* material;
	 };
}
#endif


