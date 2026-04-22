#include "SecurityCamera.hpp"
#include "Validator.hpp"
#include <iostream>

// Initialize constants to avoid magic numbers and make the code more readable and maintainable
static const int MAX_CAMERA_INFO_INDEX = 7;
static const int MIN_CAMERA_INFO_INDEX = 1;
static const int TRUE_INDEX = 1;
static const int FALSE_INDEX = 0;
static const int CAMERA_DEVICE_LIST_INDEX = 4;

enum SecurityCameraOptions {
	CHANGE_NAME_OPTION = 1,
	ACTIVATE_OPTION = 2,
	DEACTIVATE_OPTION = 3,
	CHANGE_CONNECTION_STATUS_OPTION = 4,
	CHANGE_MANUFACTURER_OPTION = 5,
	CHANGE_POWER_OPTION = 6,
	CHANGE_QUALITY_OPTION = 7
};

const std::vector<std::string> SecurityCamera::powerSupplyList = {
	"battery",
	"mains",
	"battery+solar"
};

const std::vector<std::string> SecurityCamera::cameraQualitiesList = {
	"720p",
	"1080p",
	"4K"
};



SecurityCamera::SecurityCamera(
	std::string deviceID, 
	std::string manufacturer, 
	std::string name, 
	bool status, 
	bool connectionStatus, 
	std::string power, 
	std::string quality
) : Device(deviceID, manufacturer, name, status, connectionStatus, deviceTypes[CAMERA_DEVICE_LIST_INDEX]),
	power(power),
	quality(quality) {}



void SecurityCamera::interactionEvent(Validator& validatorInstance)
{
	if (this->status)
	{
		std::cout << "\nNow viewing camera: " << this->getName() << "\n";
	}
	else
	{
		std::cout << "\n" << this->name << " security camera is currently off. Please turn it on to interact with it.\n";
	}
}


void SecurityCamera::viewInfo(bool showAllDetails)
{
	Device::viewInfo(showAllDetails);
	if (showAllDetails)
	{
		std::cout << "\nPower			: " << this->power;
		std::cout << "\nQuality			: " << this->quality;
	}
}


void SecurityCamera::printEditableDeviceAttributes()
{
	Device::printEditableDeviceAttributes();
	std::cout << "\n" << CHANGE_POWER_OPTION << ". Power";
	std::cout << "\n" << CHANGE_QUALITY_OPTION << ". Quality\n";
}


void SecurityCamera::changePower(Validator& validatorInstance,const std::vector<std::string>& powerSupplyList)
{
	this->power = validatorInstance.showOptionsAndGetChoice(powerSupplyList, "power supplies");
	std::cout << "\nDevice power supply is now: " << this->power << "\n";
}


void SecurityCamera::changeQuality(Validator& validatorInstance, const std::vector<std::string>& cameraQualitiesList)
{
	this->quality = validatorInstance.showOptionsAndGetChoice(cameraQualitiesList, "camera qualities");
	std::cout << "\nDevice camera quality is now: " << this->quality << "\n";
}

// Calls functions to edit device information based on user input
void SecurityCamera::editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
	std::cout << "\nPlease select an attribute to edit\n";

	printEditableDeviceAttributes();

	switch (validatorInstance.chosenItem(MAX_CAMERA_INFO_INDEX, MIN_CAMERA_INFO_INDEX, "number"))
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
	case CHANGE_POWER_OPTION:
		this->changePower(validatorInstance, powerSupplyList);
		break;
	case CHANGE_QUALITY_OPTION:
		this->changeQuality(validatorInstance, cameraQualitiesList);
		break;
	default:
		break;
	}
}


// Getters
std::string SecurityCamera::getPower()
{
	return this->power;
}

std::string SecurityCamera::getQuality()
{
	return this->quality;
}


// Setters
void SecurityCamera::setPower(std::string power)
{
	this->power = power;
}

void SecurityCamera::setQuality(std::string quality)
{
	this->quality = quality;
}