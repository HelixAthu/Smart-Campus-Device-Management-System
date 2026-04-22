#include <memory>
#include <string>
#include <vector>
#ifndef __VALIDATOR
#define __VALIDATOR
#pragma once

class Validator
{
private:
	Validator();

	// Copy constructor and assignment operator deleted 
	Validator(const Validator&) = delete;
	Validator& operator=(const Validator&) = delete;
public:
	int validateChoice(const std::string& input, int maxInputSize, int minInputSize);
	int chosenItem(int maxInputSize, int minInputSize, const std::string& validatingType);
	std::string getValidSingleNameInput(std::string nameType);
	std::string getUserNameInput(std::string nameType);
	std::string showOptionsAndGetChoice(const std::vector<std::string>& options, const std::string& validatingType);
	bool isValidUserName(const std::string& name);
	
	// SINGLETON DESIGN PATTERN
	static Validator& getInstance();
	
	~Validator();
};

#endif // !__VALIDATOR
