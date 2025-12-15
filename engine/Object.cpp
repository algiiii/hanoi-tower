#include "engine.h"

#include <GL/freeglut.h>

//initialization of static variables
unsigned int Eng::Object::nextId = 0;
 
Eng::Object::Object(std::string name)
{
	 this->name = name; 
	 id = nextId++;
}; 

unsigned int Eng::Object::getId() const {
	 return this->id; 
}

std::string Eng::Object::getName() const {
	 return this->name;
}
void Eng::Object::setName(std:: string newName)
{
	 this->name = newName;
}