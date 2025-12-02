
#pragma once
#include "Object.h"
#include<string.h>
#include <windows.h> 
#include <GL/gl.h>
#include <GL/glu.h>   
#include <fstream>
#include <vector>
#include <iostream>

namespace texture
{
	 class Texture : public obj::Object
	 {

	 public:
		  Texture(std::string name);

		  void loadFromFile(std::string path); 
		  void render(); 
	 private:
			 
		  unsigned char* data;
		  unsigned int id;
		  static int nextId;
	 };
}