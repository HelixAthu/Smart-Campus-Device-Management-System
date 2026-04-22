#include "Projector.hpp"
#include "Validator.hpp"
#include <iostream>


// Initialize constants to avoid magic numbers and make the code more readable and maintainable
static const int MAX_PROJECTOR_INFO_INDEX = 7;
static const int MIN_PROJECTOR_INFO_INDEX = 1;
static const int TRUE_INDEX = 1;
static const int FALSE_INDEX = 0;
static const int MAX_BRIGHTNESS_LEVEL = 100;
static const int MIN_BRIGHTNESS_LEVEL = 0;
static const int PROJECTOR_DEVICE_LIST_INDEX = 2;

enum ProjectorOptions {
	CHANGE_NAME_OPTION = 1,
	ACTIVATE_OPTION = 2,
	DEACTIVATE_OPTION = 3,
	CHANGE_CONNECTION_STATUS_OPTION = 4,
	CHANGE_MANUFACTURER_OPTION = 5,
	CHANGE_BRIGHTNESS_OPTION = 6,
	CHANGE_INPUT_TYPE_OPTION = 7
};

const std::vector<std::string> Projector::projectorIputTypes = {
	"VGA",
	"HDMI",
	"wireless"
};


Projector::Projector(
std::string deviceID, 
std::string manufacturer, 
std::string name, 
bool status, 
bool connectionStatus, 
std::string inputType, 
int brightnessLevel
) : Device(deviceID, manufacturer, name, status, connectionStatus, deviceTypes[PROJECTOR_DEVICE_LIST_INDEX]),
	inputType(inputType), 
	brightnessLevel(brightnessLevel) {}



void Projector::interactionEvent(Validator& validatorInstance)
{
	if (this->status)
	{
		this->changeBrightness(validatorInstance);
		this->changeInputType(validatorInstance);
	}
	else
	{
		std::cout << "\n" << this->name << " projector is currently off. Please turn it on to interact with it.\n";
	}
}

void Projector::printEditableDeviceAttributes()
{
	Device::printEditableDeviceAttributes();
	std::cout << "\n" << CHANGE_INPUT_TYPE_OPTION << ". Input type";
	std::cout << "\n" << CHANGE_BRIGHTNESS_OPTION << ". Brightness level\n";
}


void Projector::changeInputType(Validator& validatorInstance)
{
	this->inputType = validatorInstance.showOptionsAndGetChoice(projectorIputTypes, "input types");
	std::cout << "\nDevice input type is now: " << this->inputType << "\n";
}


void Projector::changeBrightness(Validator& validatorInstance)
{
	this->brightnessLevel = validatorInstance.chosenItem(MAX_BRIGHTNESS_LEVEL, MIN_BRIGHTNESS_LEVEL, "brightness level");
	std::cout << "\nDevice brightness level is now: " << this->brightnessLevel << "\n";
}


// Calls functions to edit device information based on user input
void Projector::editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
	printEditableDeviceAttributes();

	switch (validatorInstance.chosenItem(MAX_PROJECTOR_INFO_INDEX, MIN_PROJECTOR_INFO_INDEX, "number"))
	{
	case CHANGE_NAME_OPTION:
		this->changeName(managerInstance, validatorInstance, selectedRoomIndex);
		break;
	case ACTIVATE_OPTION:
		this->activate();
		std::cout << "\nDevice status is now: " << this->status << "\n";
		break;
	case DEACTIVATE_OPTION:
		this->deactivate();
		std::cout << "\nDevice status is now: " << this->status << "\n";
		break;
	case CHANGE_CONNECTION_STATUS_OPTION:
		this->changeConnectionStatus(validatorInstance);
		break;
	case CHANGE_MANUFACTURER_OPTION:
		this->changeManufacturer(validatorInstance);
		break;
	case CHANGE_INPUT_TYPE_OPTION:
		this->changeInputType(validatorInstance);
		break;
	case CHANGE_BRIGHTNESS_OPTION:
		this->changeBrightness(validatorInstance);
		break;
	default:
		break;
	}
}

void Projector::viewInfo(bool showAllDetails)
{
	Device::viewInfo(showAllDetails);
	if (showAllDetails)
	{
		std::cout << "\nInput type		: " << this->inputType;
		std::cout << "\nBrightness level	: " << this->brightnessLevel;
	}
}


// Getters
std::string Projector::getInputType()
{
	return this->inputType;
}

int Projector::getBrightnessLevel()
{
	return this->brightnessLevel;
}


// Setters
void Projector::setInputType(std::string inputType)
{
	this->inputType = inputType;
}

void Projector::setBrightnessLevel(int brightnessLevel)
{
	this->brightnessLevel = brightnessLevel;
}