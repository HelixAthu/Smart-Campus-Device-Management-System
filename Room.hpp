#include "Device.hpp"
#include <memory>
#include <vector>
#include <string>
#ifndef __ROOM
#define __ROOM
#pragma once

class Room
{
private:
    std::string roomID;
    std::string roomName;
    std::vector<std::unique_ptr<Device>> devices;
public:
    Room(std::string roomID, std::string roomName);

    // Main methods
    void displayDevices(bool showAllDetails);
    void displayDeviceConnections();
    void addDevice(std::unique_ptr<Device> device);
    void removeDevice(int deviceIndex);
    void activateAllDevices();
    void deactivateAllDevices();

    std::string getRoomID();
    std::string getRoomName();
    std::vector<std::unique_ptr<Device>>& getDevices();

    void setRoomName(std::string roomName);
};

#endif // !__ROOM