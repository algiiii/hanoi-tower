#pragma once

class  ENG_API Object
{
public: 
	Object(std::string name);
	
	unsigned int getId() const;
		
	std::string getName() const;
	void setName(std::string newName);
	virtual ~Object() = default;
	virtual void render(const glm::mat4 &worldMatrix) const = 0;
private:
	static unsigned int nextId; 
	std::string name;
	unsigned int id;
};

