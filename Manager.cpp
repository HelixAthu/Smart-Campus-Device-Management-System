#include "Manager.hpp"
#include "AirConditioner.hpp"
#include "RoomLighting.hpp"
#include "Projector.hpp"
#include "DoorLock.hpp"
#include "Device.hpp"
#include "SecurityCamera.hpp"
#include <iostream>

// Initialized constant to avoid magic numbers in the code and make it more readable and maintainable
static const int ARRAY_INDEX_CHANGER = 1;


Manager::Manager()
{
    Manager::readRoomsFromFile("datafile.txt"); // Get the data initially
}

// Singleton design pattern implementation to ensure only one instance of Manager exists
Manager& Manager::getInstance() 
{
    static std::unique_ptr<Manager> instance(new Manager());
    return *instance;
}


Manager::~Manager() {}


void Manager::addRoom(std::unique_ptr<Room> room)
{
	this->rooms.push_back(std::move(room));
}


void Manager::addRoom(std::string roomName) // OVERLOAD
{	
    if (!isRoomExisting(roomName))
    {
        this->rooms.push_back(std::make_unique<Room>(("r" + std::to_string(this->getAllRooms().size())), roomName));
	}
    else
    {
        std::cout << "\nA room with the name '" << roomName << "' already exists\n";
    }
}


// Saves the data to the system database
void Manager::saveCurrentRoomsToFile(const std::string& fileName)
{
    // Clear the file before writing
    std::ofstream outfile(fileName, std::ios::trunc);
    
    if (!outfile.is_open()) 
    {
        std::cerr << "Could not open " << fileName << " for writing\n";
        return;
    }

    for (int i = 0; i < rooms.size(); i++)
    {
        if (rooms[i]->getDevices().empty())
        {
            outfile << rooms[i]->getRoomID() << " "
                << rooms[i]->getRoomName() << " "
                << "NoDevices"
                << "\n";
        }
        else
        {
            for (int j = 0; j < rooms[i]->getDevices().size(); j++)
            {
                outfile << rooms[i]->getRoomID() << " "
                    << rooms[i]->getRoomName() << " "
                    << rooms[i]->getDevices()[j]->getDeviceType() << " "
                    << rooms[i]->getDevices()[j]->getName() << " "
                    << rooms[i]->getDevices()[j]->getDeviceID() << " "
                    << rooms[i]->getDevices()[j]->getManufacturer() << " ";

                if (rooms[i]->getDevices()[j]->getDeviceType() == "AirConditioner")
                {
                    outfile << dynamic_cast<AirConditioner*>(rooms[i]->getDevices()[j].get())->getTemperature() << " ";
                }
                else if (rooms[i]->getDevices()[j]->getDeviceType() == "RoomLighting")
                {
                    outfile << dynamic_cast<RoomLighting*>(rooms[i]->getDevices()[j].get())->getBrightnessLevel() << " ";
                }
                else if (rooms[i]->getDevices()[j]->getDeviceType() == "Projector")
                {
                    outfile << dynamic_cast<Projector*>(rooms[i]->getDevices()[j].get())->getInputType() << " " << dynamic_cast<Projector*>(rooms[i]->getDevices()[j].get())->getBrightnessLevel();
                }
                else if (rooms[i]->getDevices()[j]->getDeviceType() == "DoorLock")
                {
                    outfile << dynamic_cast<DoorLock*>(rooms[i]->getDevices()[j].get())->getLockedStatus() << " " << dynamic_cast<DoorLock*>(rooms[i]->getDevices()[j].get())->getLastOpenedBy();
                }
                else if (rooms[i]->getDevices()[j]->getDeviceType() == "SecurityCamera")
                {
                    outfile << dynamic_cast<SecurityCamera*>(rooms[i]->getDevices()[j].get())->getQuality() << " " << dynamic_cast<SecurityCamera*>(rooms[i]->getDevices()[j].get())->getPower();
                }
                outfile << "\n";
            }
        }
    }
	outfile.close();
    std::cout << "Rooms saved to " << fileName << "\n";

    // Reload the file to update system state in real time
    readRoomsFromFile(fileName);

}


bool Manager::isRoomExisting(std::string& roomName) 
{
    for (int i = 0; i < rooms.size(); i++)
    {
		if (rooms[i]->getRoomName() == roomName)
        {
			return true;
		}
	}
	return false;
}


void Manager::duplicateRoom(int roomIndex)
{
	this->addRoom(std::make_unique<Room>(
        ("r" + std::to_string(this->getAllRooms().size() + ARRAY_INDEX_CHANGER)),
        (this->getAllRooms()[roomIndex]->getRoomName() + "_copy")
	));

    for (int i = 0; i < this->getAllRooms()[roomIndex]->getDevices().size(); i++)
    {
        if (this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceType() == "AirConditioner")
        {
			this->getAllRooms().back()->addDevice(std::make_unique<AirConditioner>(
				this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceID() + "_copy",
				this->getAllRooms()[roomIndex]->getDevices()[i]->getManufacturer(),
				this->getAllRooms()[roomIndex]->getDevices()[i]->getName() + "_copy",
				this->getAllRooms()[roomIndex]->getDevices()[i]->getStatus(),
				this->getAllRooms()[roomIndex]->getDevices()[i]->getConnectionStatus(),
				dynamic_cast<AirConditioner*>(this->getAllRooms()[roomIndex]->getDevices()[i].get())->getTemperature()
			));
        }
        else if (this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceType() == "DoorLock")
        {
            this->getAllRooms().back()->addDevice(std::make_unique<DoorLock>(
                this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceID() + "_copy",
                this->getAllRooms()[roomIndex]->getDevices()[i]->getManufacturer(),
                this->getAllRooms()[roomIndex]->getDevices()[i]->getName() + "_copy",
                this->getAllRooms()[roomIndex]->getDevices()[i]->getStatus(),
				this->getAllRooms()[roomIndex]->getDevices()[i]->getConnectionStatus(),
				dynamic_cast<DoorLock*>(this->getAllRooms()[roomIndex]->getDevices()[i].get())->getLastOpenedBy(),
				dynamic_cast<DoorLock*>(this->getAllRooms()[roomIndex]->getDevices()[i].get())->getLockedStatus()
            ));
		}
        else if (this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceType() == "Projector")
        {
            this->getAllRooms().back()->addDevice(std::make_unique<Projector>(
                this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceID() + "_copy",
                this->getAllRooms()[roomIndex]->getDevices()[i]->getManufacturer(),
                this->getAllRooms()[roomIndex]->getDevices()[i]->getName() + "_copy",
                this->getAllRooms()[roomIndex]->getDevices()[i]->getStatus(),
				this->getAllRooms()[roomIndex]->getDevices()[i]->getConnectionStatus(),
				dynamic_cast<Projector*>(this->getAllRooms()[roomIndex]->getDevices()[i].get())->getInputType(),
				dynamic_cast<Projector*>(this->getAllRooms()[roomIndex]->getDevices()[i].get())->getBrightnessLevel()
            ));
        }
        else if (this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceType() == "RoomLighting")
        {
            this->getAllRooms().back()->addDevice(std::make_unique<RoomLighting>(
                this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceID() + "_copy",
                this->getAllRooms()[roomIndex]->getDevices()[i]->getManufacturer(),
                this->getAllRooms()[roomIndex]->getDevices()[i]->getName() + "_copy",
                this->getAllRooms()[roomIndex]->getDevices()[i]->getStatus(),
				this->getAllRooms()[roomIndex]->getDevices()[i]->getConnectionStatus(),
				dynamic_cast<RoomLighting*>(this->getAllRooms()[roomIndex]->getDevices()[i].get())->getBrightnessLevel()
            ));
        }
        else if (this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceType() == "SecurityCamera")
        {
            this->getAllRooms().back()->addDevice(std::make_unique<SecurityCamera>(
                this->getAllRooms()[roomIndex]->getDevices()[i]->getDeviceID() + "_copy",
                this->getAllRooms()[roomIndex]->getDevices()[i]->getManufacturer(),
                this->getAllRooms()[roomIndex]->getDevices()[i]->getName() + "_copy",
                this->getAllRooms()[roomIndex]->getDevices()[i]->getStatus(),
				this->getAllRooms()[roomIndex]->getDevices()[i]->getConnectionStatus(),
				dynamic_cast<SecurityCamera*>(this->getAllRooms()[roomIndex]->getDevices()[i].get())->getPower(),
				dynamic_cast<SecurityCamera*>(this->getAllRooms()[roomIndex]->getDevices()[i].get())->getQuality()
            ));
        }
    }
}


void Manager::searchDevice(std::string deviceID)
{
	std::cout << "Searching for device\n";

    for (int i = 0; i < this->rooms.size(); i++)
    {
        for (int j = 0; j < this->rooms[i]->getDevices().size(); j++)
        {
            if (this->rooms[i]->getDevices()[j]->getDeviceID() == deviceID)
			{
				std::cout << "\nDevice found in room " << this->rooms[i]->getRoomName() << " with device index number " << (j + 1);
				this->rooms[i]->getDevices()[j]->viewInfo(true);
				return;
            }
        }
    }

	std::cout << "\nDevice not found\n";
}


void Manager::displayAllConnectedOrDisconnectedDevices(bool isConnected)
{
    for (int i = 0; i < this->rooms.size(); i++)
    {
        for (int j = 0; j < this->rooms[i]->getDevices().size(); j++)
        {
            if (this->rooms[i]->getDevices()[j]->getConnectionStatus() && isConnected)
            {
				std::cout << "\n" << this->rooms[i]->getDevices()[j]->getName() << " [type = " << this->rooms[i]->getDevices()[j]->getDeviceType() << "] in room " << this->rooms[i]->getRoomName() << " is connected";
			}
            else if (!this->rooms[i]->getDevices()[j]->getConnectionStatus() && !isConnected)
            {
				std::cout << "\n" << this->rooms[i]->getDevices()[j]->getName() << " [type = " << this->rooms[i]->getDevices()[j]->getDeviceType() << "] in room " << this->rooms[i]->getRoomName() << " is disconnected";
            }
        }
    }
}


// Adds objects by getting attrubutes from the room
void Manager::readRoomsFromFile(const std::string& filename) {
    rooms.clear();

    std::ifstream infile(filename);
    if (!infile.is_open()) {
        std::cerr << "Could not open " << filename << "\n";
        return;
    }

    while (infile) {
        std::string roomID;
        std::string roomName;
        std::string deviceType;
        std::string deviceID;
        std::string deviceName;
        std::string manufacturer;

        // read the common fields
        if (!(infile >> roomID >> roomName >> deviceType)) {
            break; // stop if we can't read the basics
        }

        if (deviceType == "NoDevices") {
            addRoom(std::make_unique<Room>(roomID, roomName));
            continue; // skip device parsing
        }

        // Otherwise, read device fields
        if (!(infile >> deviceName >> deviceID >> manufacturer)) {
            break; // malformed line
        }

        if (!isRoomExisting(roomName)) {
            addRoom(std::make_unique<Room>(roomID, roomName));
        }

        for (int i = 0; i < rooms.size(); ++i) {
            if (rooms[i]->getRoomName() == roomName) {
                if (deviceType == "AirConditioner") {
                    int temperature;
                    infile >> temperature;
                    rooms[i]->addDevice(std::make_unique<AirConditioner>(
                        deviceID, manufacturer, deviceName, false, true, temperature));
                }
                else if (deviceType == "RoomLighting") {
                    int brightness;
                    infile >> brightness;
                    rooms[i]->addDevice(std::make_unique<RoomLighting>(
                        deviceID, manufacturer, deviceName, false, true, brightness));
                }
                else if (deviceType == "Projector") {
                    std::string inputType;
                    int brightness;
                    infile >> inputType >> brightness;
                    rooms[i]->addDevice(std::make_unique<Projector>(
                        deviceID, manufacturer, deviceName, false, true, inputType, brightness));
                }
                else if (deviceType == "DoorLock") {
                    bool lockedVal;
                    std::string lastOpenedBy;
                    infile >> lockedVal >> lastOpenedBy;
                    rooms[i]->addDevice(std::make_unique<DoorLock>(
                        deviceID, manufacturer, deviceName, false, true, lastOpenedBy, lockedVal));
                }
                else if (deviceType == "SecurityCamera") {
                    std::string quality;
                    std::string power;
                    infile >> quality >> power;
                    rooms[i]->addDevice(std::make_unique<SecurityCamera>(
                        deviceID, manufacturer, deviceName, false, true, power, quality));
                }
                break;
            }
        }
    }
}


// Getters
std::vector<std::unique_ptr<Room>>& Manager::getAllRooms()
{
	return rooms;
}