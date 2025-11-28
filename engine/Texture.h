
#pragma once
#include "Object.h"
#include<string.h>


namespace texture
{
	 class Texture : public obj::Object
	 {

	 public:
		  Texture(std::string name);

		  void loadFromFile(std::string path); 
		  void render(const glm::mat4& worldMatrix) const override;
	 private:
	 
				
	 };
}