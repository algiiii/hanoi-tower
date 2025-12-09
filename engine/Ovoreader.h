#pragma once

//da sistemare 

class ENG_API OvoReader {
public: 
	 OvoReader();
	 ~OvoReader() = default;
	 Eng::Node* readFile(const std::string& filePath); 

private: 
	 std::map<std::string, Eng::Material*> materials;
	 Eng::Node* recursiveLoad(FILE* dat, const std::string& path); 
};