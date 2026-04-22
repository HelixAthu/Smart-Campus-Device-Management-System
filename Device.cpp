#include "Device.hpp"
#include "Manager.hpp"
#include "Validator.hpp"
#include "SecurityCamera.hpp"
#include "AirConditioner.hpp"
#include "Projector.hpp"
#include "RoomLighting.hpp"
#include "DoorLock.hpp"
#include <iostream>
#include <string>
#include <memory>

// Initialized constants to avoid magic numbers in the code and make it more readable and maintainable
static const int NUMBER_OF_DEVICES = 5;
static const int MAX_AC_TEMPERATURE = 30;
static const int MIN_AC_TEMPERATURE = 17;
static const int ARRAY_INDEX_CHANGER = 1;
static const int MAX_BRIGHTNESS = 100;
static const int MIN_BRIGHTNESS = 0;
static const int TRUE_INDEX = 1;
static const int FALSE_INDEX = 0;
static const int NUMBER_OF_BASE_DEVICE_ATTRIBUTES = 5;


const std::vector<std::string> Device::deviceTypes = {
	"AirConditioner",
	"RoomLighting",
	"Projector",
	"DoorLock",
	"SecurityCamera"
};


const std::string Device::baseDeviceAttributes[NUMBER_OF_BASE_DEVICE_ATTRIBUTES] = {
	"Device name",
	"Activate device",
	"Deactivate device",
	"Device connection status",
	"Device manufacturer"
};


Device::Device(
	std::string deviceID,
	std::string manufacturer,
	std::string name,
	bool status,
	bool connectionStatus,
	std::string deviceType
	) : deviceID(deviceID),
		manufacturer(manufacturer),
		name(name),
		status(status),
		connectionStatus(connectionStatus),
		deviceType(deviceType) {}


// Main methods
void Device::interactionEvent(Validator& validatorInstance)
{
	std::cout << "Generic device interaction\n";
}

void Device::viewInfo(bool showAllDetails)	
{
	if (showAllDetails)
	{
		std::cout << "\nDevice ID		: " << this->deviceID;
		std::cout << "\nDevice name		: " << this->name;
		std::cout << "\nDevice manufacturer	: " << this->manufacturer;
		std::cout << "\nDevice type		: " << this->deviceType;
		std::cout << "\nDevice status		: " << this->status;
		std::cout << "\nDevice connection status: " << this->connectionStatus;
	}
	else
	{
		std::cout << "\nID			: " << this->deviceID;
		std::cout << "\nName			: " << this->name;
	}
}


void Device::printDeviceTypes() {
	for (int i = 0; i < NUMBER_OF_DEVICES; i++)
	{
		std::cout << "\n" << (i + ARRAY_INDEX_CHANGER) << ". " << Device::getDeviceTypes()[i];
	}
}


void Device::activate()	
{
	this->status = true;
}


void Device::deactivate()
{
	this->status = false;
}


void Device::addAC(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex, std::string roomName, std::string deviceName)
{
	managerInstance.getAllRooms()[selectedRoomIndex]->addDevice(
		std::make_unique<AirConditioner>(
			(roomName + "." + deviceName),
			validatorInstance.getValidSingleNameInput("manufacturer"),
			deviceName,
			false,
			true,
			validatorInstance.chosenItem(MAX_AC_TEMPERATURE, MIN_AC_TEMPERATURE, "temperature")
		)
	);
}


void Device::changeName(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
	std::cout << "\nChanging door lock's name\n";

	this->name = getValidDeviceName(managerInstance, validatorInstance, selectedRoomIndex);
	this->deviceID = managerInstance.getAllRooms()[selectedRoomIndex]->getRoomName() + "." + this->name;	// Update device ID to reflect the new name

	std::cout << "\nDevice name is now: " << this->name;
	std::cout << "\nDevice id is now: " << this->deviceID << "\n";
}


void Device::changeConnectionStatus(Validator& validatorInstance)
{
	this->connectionStatus = validatorInstance.chosenItem(TRUE_INDEX, FALSE_INDEX, "connection status");
	std::cout << "\nDevice connection status is now: " << this->connectionStatus << "\n";
}


void Device::changeManufacturer(Validator& validatorInstance)
{
	this->manufacturer = validatorInstance.getValidSingleNameInput("manufacturer");
	std::cout << "\nDevice manufacturer is now: " << this->manufacturer << "\n";
}


void Device::addRoomLighting(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex, std::string roomName, std::string deviceName)
{
	managerInstance.getAllRooms()[selectedRoomIndex]->addDevice(
		std::make_unique<RoomLighting>(
			(roomName + "." + deviceName),
			validatorInstance.getValidSingleNameInput("manufacturer"),
			deviceName,
			false,
			true,
			validatorInstance.chosenItem(MAX_BRIGHTNESS, MIN_BRIGHTNESS, "brightness level")
		)
	);
}


void Device::addProjector(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex, std::string roomName, std::string deviceName)
{
	managerInstance.getAllRooms()[selectedRoomIndex]->addDevice(
		std::make_unique<Projector>(
			(roomName + "." + deviceName),
			validatorInstance.getValidSingleNameInput("manufacturer"),
			deviceName,
			false,
			true,
			validatorInstance.showOptionsAndGetChoice(Projector::projectorIputTypes, "input types"),
			validatorInstance.chosenItem(MAX_BRIGHTNESS, MIN_BRIGHTNESS, "brightness level")
		)
	);
}


void Device::addDoorLock(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex, std::string roomName, std::string deviceName)
{
	managerInstance.getAllRooms()[selectedRoomIndex]->addDevice(
		std::make_unique<DoorLock>(
			(roomName + "." + deviceName),
			validatorInstance.getValidSingleNameInput("manufacturer"),
			deviceName,
			false,
			true,
			validatorInstance.getUserNameInput("last opened by"),
			validatorInstance.chosenItem(TRUE_INDEX, FALSE_INDEX, "locked status")
		)
	);
}


void Device::addSecurityCamera(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex, std::string roomName, std::string deviceName)
{
	managerInstance.getAllRooms()[selectedRoomIndex]->addDevice(
		std::make_unique<SecurityCamera>(
			(roomName + "." + deviceName),
			validatorInstance.getValidSingleNameInput("manufacturer"),
			deviceName,
			false,
			true,
			validatorInstance.showOptionsAndGetChoice(SecurityCamera::powerSupplyList, "power supply type"),
			validatorInstance.showOptionsAndGetChoice(SecurityCamera::cameraQualitiesList, "camera qualities")
		)
	);
}


// Plugs in the right device creation method based on the device type being made
void Device::deviceMaker(std::string deviceType, Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
	std::cout << "\nMaking a " << deviceType << " device\n";

	std::unique_ptr<std::string> deviceName(new std::string(getValidDeviceName(managerInstance, validatorInstance, selectedRoomIndex)));
	std::unique_ptr<std::string> roomName(new std::string(managerInstance.getAllRooms()[selectedRoomIndex]->getRoomName()));

	if (deviceType == "AirConditioner")
	{
		addAC(managerInstance, validatorInstance, selectedRoomIndex, *roomName, *deviceName);
	}
	else if (deviceType == "RoomLighting")
	{
		addRoomLighting(managerInstance, validatorInstance, selectedRoomIndex, *roomName, *deviceName);
	}
	else if (deviceType == "Projector")
	{
		addProjector(managerInstance, validatorInstance, selectedRoomIndex, *roomName, *deviceName);
	}
	else if (deviceType == "DoorLock")
	{
		addDoorLock(managerInstance, validatorInstance, selectedRoomIndex, *roomName, *deviceName);
	}
	else if (deviceType == "SecurityCamera")
	{
		addSecurityCamera(managerInstance, validatorInstance, selectedRoomIndex, *roomName, *deviceName);
	}
}


std::string Device::getValidDeviceName(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
	while (true)
	{
		std::cout << "\nPlease enter a name for the device\n";

		std::unique_ptr<std::string> deviceName(new std::string(validatorInstance.getValidSingleNameInput("device")));

		std::unique_ptr<bool> isNameExisting(new bool(false));

		for (int i = 0; i < managerInstance.getAllRooms()[selectedRoomIndex]->getDevices().size(); i++)
		{
			std::unique_ptr<std::string> existingName(
				new std::string(managerInstance.getAllRooms()[selectedRoomIndex]->getDevices()[i]->getName())
			);

			if (*existingName == *deviceName)
			{
				*isNameExisting = true;
				break;
			}
		}

		if (!*isNameExisting)
		{
			return *deviceName;
		}
		else
		{
			std::cout << "\nDevice name already exists, please enter a different name\n";
		}
	}
}

void Device::editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
	std::cout << "Editing generic device info\n";
}

void Device::printEditableDeviceAttributes()
{
	for (int i = 0; i < NUMBER_OF_BASE_DEVICE_ATTRIBUTES; i++)
	{
		std::cout << "\n" << (i + ARRAY_INDEX_CHANGER) << ". " << baseDeviceAttributes[i];
	}
}


// Getters
std::string Device::getDeviceID()
{
	return this->deviceID;
}

std::string Device::getManufacturer()
{
	return this->manufacturer;
}

bool Device::getStatus()
{
	return this->status;
}

bool Device::getConnectionStatus()
{
	return this->connectionStatus;
}

std::string Device::getName()
{
	return this->name;
}

std::string Device::getDeviceType()
{
	return this->deviceType;
}

const std::vector<std::string>& Device::getDeviceTypes()
{
	return deviceTypes;
}


// Setters
void Device::setDeviceID(std::string deviceID)
{
	this->deviceID = deviceID;
}

void Device::setName(std::string name)
{
	this->name = name;
}

void Device::setConnectionStatus(bool connectionStatus)
{
	this->connectionStatus = connectionStatus;
}