#include "RoomLighting.hpp"
#include "Validator.hpp"
#include <iostream>

// Initialize constants to avoid magic numbers and make the code more readable and maintainable
static const int MAX_LIGHTING_INFO_INDEX = 6;
static const int MIN_LIGHTING_INFO_INDEX = 1;
static const int TRUE_INDEX = 1;
static const int FALSE_INDEX = 0;
static const int MAX_BRIGHTNESS_LEVEL = 100;
static const int MIN_BRIGHTNESS_LEVEL = 0;
static const int LIGHTING_DEVICE_LIST_INDEX = 1;


enum RoomLightingOptions {
	CHANGE_NAME_OPTION = 1,
	ACTIVATE_OPTION = 2,
	DEACTIVATE_OPTION = 3,
	CHANGE_CONNECTION_STATUS_OPTION = 4,
	CHANGE_MANUFACTURER_OPTION = 5,
	CHANGE_BRIGHTNESS_OPTION = 6,
};


RoomLighting::RoomLighting(
	std::string deviceID,
	std::string manufacturer,
	std::string name,
	bool status,
	bool connectionStatus,
	int brightnessLevel
) : Device(deviceID, manufacturer, name, status, connectionStatus, deviceTypes[LIGHTING_DEVICE_LIST_INDEX]),
	brightnessLevel(brightnessLevel) {}


void RoomLighting::interactionEvent(Validator& validatorInstance)
{
	if (this->status)
	{
		this->changeBrightness(validatorInstance);
	}
	else
	{
		std::cout << "\n" << this->name << " room lighting is currently off. Please turn it on to interact with it.\n";
	}
}


void RoomLighting::viewInfo(bool showAllDetails)
{
	Device::viewInfo(showAllDetails);
	if (showAllDetails)
	{
		std::cout << "\nBrightness level	: " << this->brightnessLevel;
	}
}


void RoomLighting::printEditableDeviceAttributes()
{
	Device::printEditableDeviceAttributes();
	std::cout << "\n" << MAX_LIGHTING_INFO_INDEX << ". Brightness level\n";
}


void RoomLighting::changeBrightness(Validator& validatorInstance)
{
	this->brightnessLevel = validatorInstance.chosenItem(MAX_BRIGHTNESS_LEVEL, MIN_BRIGHTNESS_LEVEL, "brightness level");
	std::cout << "\nDevice brightness level is now: " << this->brightnessLevel << "\n";
}


// Call functions based on chosen edit attribute options
void RoomLighting::editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
	printEditableDeviceAttributes();
	
	switch (validatorInstance.chosenItem(MAX_LIGHTING_INFO_INDEX, MIN_LIGHTING_INFO_INDEX, "number"))
	{
	case CHANGE_NAME_OPTION:
		this->changeName(managerInstance, validatorInstance, selectedRoomIndex);
		break;
	case ACTIVATE_OPTION:
		this->activate();
		std::cout << "\nDevice activated\n";
		break;
	case DEACTIVATE_OPTION:
		this->deactivate();
		std::cout << "\nDevice deactivated\n";
		break;
	case CHANGE_CONNECTION_STATUS_OPTION:
		this->changeConnectionStatus(validatorInstance);
		break;
	case CHANGE_MANUFACTURER_OPTION:
		this->changeManufacturer(validatorInstance);
		break;
	case CHANGE_BRIGHTNESS_OPTION:
		this->changeBrightness(validatorInstance);
		break;
	default:
		break;
	}
}


// Getters
int RoomLighting::getBrightnessLevel()
{
	return this->brightnessLevel;
}


// Setters
void RoomLighting::setBrightnessLevel(int brightnessLevel)
{
	this->brightnessLevel = brightnessLevel;
}