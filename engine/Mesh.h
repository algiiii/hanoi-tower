
#pragma once






	 class ENG_API Mesh :public Node
	 {
		  public:
				Mesh(std::string name, Node* parent, glm::mat4 matrix);



				struct Vertex {
					 glm::vec3 vertex; 
					 glm::vec3 normal;
				};



			
				void render(const glm::mat4 &worldMatrix) const override;
				/*
					 capire come fare in modo che venga disegnata la mesh, quindi capire he tipo di triangolo costruire etc. 
					 Chiedere al prof come poterlo implementare.
				*/
				~Mesh() = default;
				
		private:
			 
			 std::vector <Vertex > verticies;
	 };



