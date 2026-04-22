#include "Room.hpp"
#include <iostream>
#include <vector>


// Initialize constants to avoid magic numbers and make the code more readable and maintainable
static const int ARRAY_INDEX_CHANGER = 1;

Room::Room(std::string roomID, std::string roomName) : roomID(roomID), roomName(roomName) {};


void Room::displayDevices(bool showAllDetails)
{
    for (int i = 0; i < devices.size(); i++)
    {
		std::cout << "\n" << (i + ARRAY_INDEX_CHANGER) << ".";
        devices[i]->viewInfo(showAllDetails);
        std::cout << "\n";
    }
}


void Room::displayDeviceConnections()
{
    std::cout << "Displaying device connections\n";
}


void Room::addDevice(std::unique_ptr<Device> device)
{
    devices.push_back(std::move(device));
}


void Room::removeDevice(int deviceIndex)
{
	devices.erase(devices.begin() + deviceIndex);
}


void Room::activateAllDevices()
{
    for (int i = 0; i < devices.size(); i++)
    {
        devices[i]->activate();
    }
}


void Room::deactivateAllDevices()
{
    for (int i = 0; i < devices.size(); i++)
    {
        devices[i]->deactivate();
    }
}


// Getters
std::string Room::getRoomID()
{
    return this->roomID;
}

std::string Room::getRoomName()
{
    return this->roomName;
}

std::vector<std::unique_ptr<Device>>& Room::getDevices()
{
    return this->devices;
}


// Setters
void Room::setRoomName(std::string roomName)
{
    this->roomName = roomName;
}