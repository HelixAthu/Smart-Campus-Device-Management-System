#include "DoorLock.hpp"
#include "Validator.hpp"
#include <iostream>

// Initialize constants to avoid magic numbers and make the code more readable and maintainable
static const int TRUE_INDEX = 1;
static const int FALSE_INDEX = 0;
static const int MAX_DOORLOCK_INFO_INDEX = 6;
static const int MIN_DOORLOCK_INFO_INDEX = 1;
static const int DOORLOCK_DEVICE_LIST_INDEX = 3;

enum DoorLockOptions {
	CHANGE_NAME_OPTION = 1,
	ACTIVATE_OPTION = 2,
	DEACTIVATE_OPTION = 3,
	CHANGE_CONNECTION_STATUS_OPTION = 4,
	CHANGE_MANUFACTURER_OPTION = 5,
	CHANGE_LOCKED_STATUS_OPTION = 6
};


DoorLock::DoorLock(
	std::string deviceID,
	std::string manufacturer,
	std::string name,
	bool status,
	bool connectionStatus,
	std::string lastOpenedBy,
	bool locked
) : Device(deviceID, manufacturer, name, status, connectionStatus, deviceTypes[DOORLOCK_DEVICE_LIST_INDEX]),
	lastOpenedBy(lastOpenedBy),
	locked(locked) {}



void DoorLock::interactionEvent(Validator& validatorInstance)
{
	if (this->status)
	{
		changeLockedStatus(validatorInstance);
	}
	else
	{
		std::cout << "\n" << this->name << " door lock is currently off. Please turn it on to interact with it.\n";
	}
}


void DoorLock::viewInfo(bool showAllDetails)
{
	Device::viewInfo(showAllDetails);

	if (showAllDetails)
	{
		std::cout << "\nLast opened by		: " << this->lastOpenedBy;
		std::cout << "\nLocked status		: " << this->locked;
	}
}


void DoorLock::changeLockedStatus(Validator& validatorInstance)
{
	std::cout << "\nChanging door lock's locked status\n";
	setLockedStatus(validatorInstance.chosenItem(TRUE_INDEX, FALSE_INDEX, "locked status"));

	std::cout << "\nNow changing last opened by\n";
	setLastOpenedBy(validatorInstance.getUserNameInput("last opened by"));

	std::cout << "\n" << this->name << " door lock's locked status is set to " << ((this->locked) ? "true" : "false") << ", by " << this->lastOpenedBy << "\n";
}


// Calls functions to edit device information based on user input
void DoorLock::editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
	printEditableDeviceAttributes();

	switch (validatorInstance.chosenItem(MAX_DOORLOCK_INFO_INDEX, MIN_DOORLOCK_INFO_INDEX, "number"))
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
	case CHANGE_LOCKED_STATUS_OPTION:
		this->changeLockedStatus(validatorInstance);
		break;
	default:
		break;
	}
}


void DoorLock::printEditableDeviceAttributes()
{
	Device::printEditableDeviceAttributes();
	std::cout << "\n" << MAX_DOORLOCK_INFO_INDEX << ". Locked status\n";
}


// Getters
std::string DoorLock::getLastOpenedBy()
{
	return this->lastOpenedBy;
}

bool DoorLock::getLockedStatus()
{
	return this->locked;
}


// Setters
void DoorLock::setLastOpenedBy(std::string lastOpenedBy)
{
	this->lastOpenedBy = lastOpenedBy;
}

void DoorLock::setLockedStatus(bool lockedStatus)
{
	this->locked = lockedStatus;
}