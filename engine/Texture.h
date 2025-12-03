
#pragma once



	 class ENG_API Texture : public Eng::Object
	 {

	 public:
		  Texture(std::string name);

		  void loadFromFile(std::string path); 
		  void render(); 
	 private:
			 
		  unsigned char* data;
	
	 };
