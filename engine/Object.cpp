#include "Object.h"
using namespace obj; 
using namespace std;

unsigned int Object::getId() {
	 return this->id; 
}


string Object::getName() {
	 return this->name;
}

void Object::setId(unsigned int newId)
{
	 this->id = newId; 
}
void Object::setName(string newName)
{
	 this->name = newName;
}

obj::Object::~Object() {
	
}