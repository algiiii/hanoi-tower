#include "Object.h"
using namespace obj; 
 
Object::Object(std::string name)
{
	 this->name = name; 
	 id = nextId++;
}; 

unsigned int Object::getId() {
	 return this->id; 
}

std:: string Object::getName() {
	 return this->name;
}
void Object::setName(std:: string newName)
{
	 this->name = newName;
}