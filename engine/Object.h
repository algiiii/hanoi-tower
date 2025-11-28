#pragma once
#include<string>
#include <glm/glm.hpp>

namespace obj
{
	 class Object
	 {
	 public: 
		  Object(std::string name);
	
		  unsigned int getId();
		
		  std::string getName();
		  void setName(std::string newName);
		  virtual ~Object() = default;
		  virtual void render(const glm::mat4 &worldMatrix) const = 0;
	 private:
		  static unsigned int nextId; 
		  std::string name;
		  unsigned int id;
	 };

}