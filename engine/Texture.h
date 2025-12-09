#pragma once

class ENG_API Texture : public Eng::Object
{
public:
	Texture(std::string name);

	void loadFromFile(std::string path); 
	void render(const glm::mat4& matrix = glm::mat4(1.0f)) const override;
private:
	//need to use another ID just for the texture
	unsigned int textureId = 0;
	unsigned char* data;
	
};
