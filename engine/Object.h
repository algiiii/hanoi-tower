
#ifndef OBJECT_H
#define OBJECT_H
#include<string>


namespace obj
{
	 class Object
	 {
	 public: 
		  unsigned int  getId();
		  void setId(unsigned int newId);
		  std::string getName();
		  void setName(std::string newName);
		  ~Object();
		virtual  void render()  = 0;
	 private: 
		  std::string name; 
		  unsigned int id;
	 };

}


#endif