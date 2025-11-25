
#ifndef TEXTURE_H
#define TEXTURE_H
#include "Object.h"
#include<string.h>


namespace texture
{
	 class Texture : public obj::Object
	 {
	 public:
		  void loadFromFile(std::string path); 
		  void render(const glm::mat4& worldMatrix) override;
	 private:
	 
				
	 };
}

#endif