#pragma once
#include<string>
#include <glm/glm.hpp>

namespace obj
{
	 class Object
	 {
	 public: 
		  unsigned int getId();
		  void setId(unsigned int newId);
		  std::string getName();
		  void setName(std::string newName);
		  virtual ~Object() = default;
		  virtual void render(const glm::mat4 &worldMatrix) const = 0;
	 private:
		  std::string name;
		  unsigned int id;
	 };

}