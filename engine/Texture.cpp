#include "Texture.h"

namespace texture
{
	 Texture::Texture(std::string name) :Object(name)
	 {
		  data = new unsigned char[];
		  
	 }


	 void Texture::loadFromFile(std::string path)
	 {	  
		  std::ifstream file(path, std::ios::binary | std::ios::ate);
		  if (!file) {
				std::cerr << "Impossibile aprire il file: " << path << std::endl;
				return;


		  }

		  std::streamsize size = file.tellg();
		  file.seekg(0, std::ios::beg);
		  this->data = new unsigned char[size];
		  if (file.read((char*)this->data, size)) {
				std::cout << "file caricato e salvato" << std::endl;

		  }
		  else {
				std::cout << "impossibile caricare i dati dal file" << std::endl;
				return; 
		  }
		  

	 }
	  void Texture::render()
	 {
			unsigned int newId = Object::getId();
			glGenTextures(1, &newId);
			glBindTexture(GL_TEXTURE_2D, Object::getId());
			
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	 
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 256, 256, 0, GL_RGB,
				 GL_UNSIGNED_BYTE, this->data);
	 //da capire se mettere qui o in un altro metodo perchè devono essere ripetutete ad ogni frame
			glBindTexture(GL_TEXTURE_2D, Object::getId());
			glEnable(GL_TEXTURE_2D);

	  }

}