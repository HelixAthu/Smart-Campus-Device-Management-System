#include "AirConditioner.hpp"
#include "Validator.hpp"
#include <iostream>


static const int AC_DEVICE_LIST_INDEX = 0;
static const int MAX_AC_TEMPERATURE = 30;
static const int MIN_AC_TEMPERATURE = 17;
static const int MAX_AC_INFO_INDEX = 6;
static const int MIN_AC_INFO_INDEX = 1;
static const int TRUE_INDEX = 1;
static const int FALSE_INDEX = 0;

enum ACOptions {
	CHANGE_NAME_OPTION = 1,
	ACTIVATE_OPTION = 2,
	DEACTIVATE_OPTION = 3,
	CHANGE_CONNECTION_STATUS_OPTION = 4,
	CHANGE_MANUFACTURER_OPTION = 5,
	CHANGE_TEMPERATURE_OPTION = 6
};


AirConditioner::AirConditioner(
	std::string deviceID,
	std::string manufacturer,
	std::string name,
	bool status,
	bool connectionStatus,
	int temperature
) : Device(deviceID, manufacturer, name, status, connectionStatus, deviceTypes[AC_DEVICE_LIST_INDEX]),
		temperature(temperature) {}



void AirConditioner::interactionEvent(Validator& validatorInstance)
{
	if (this->status)
	{
		this->changeTemperature(validatorInstance);
	}
	else
	{
		std::cout << "\n" << this->name << " AC is currently off. Please turn it on to interact with it.\n";
	}
}


void AirConditioner::changeTemperature(Validator& validatorInstance)
{
	setTemperature(validatorInstance.chosenItem(MAX_AC_TEMPERATURE, MIN_AC_TEMPERATURE, "temperature"));
	std::cout << "\n" << this->name << " AC's temperature set to: " << this->temperature << "\n";
}


void AirConditioner::editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
	printEditableDeviceAttributes();

	switch (validatorInstance.chosenItem(MAX_AC_INFO_INDEX, MIN_AC_INFO_INDEX, "number"))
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
	case CHANGE_TEMPERATURE_OPTION:
		this->changeTemperature(validatorInstance);
		break;
	default:
		break;
	}
}


void AirConditioner::printEditableDeviceAttributes()
{
	Device::printEditableDeviceAttributes();
	std::cout << "\n" << CHANGE_TEMPERATURE_OPTION << ". Device temperature";
}


void AirConditioner::viewInfo(bool showAllDetails)
{
	Device::viewInfo(showAllDetails);
	if (showAllDetails)
	{
		std::cout << "\nTemperature		: " << this->temperature;
	}
}


// Getters
int AirConditioner::getTemperature()
{
	return this->temperature;
}


// Setters
void AirConditioner::setTemperature(int temperature)
{
	this->temperature = temperature;
}