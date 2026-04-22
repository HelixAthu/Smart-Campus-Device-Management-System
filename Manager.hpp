#include <vector>
#include <string>
#include <fstream>
#include "Room.hpp"
#include <string>
#ifndef __MANAGER
#define __MANAGER
#pragma once

class Manager
{
private:
	std::vector<std::unique_ptr<Room>> rooms;
	Manager();

	// Copy constructor and assignment operator deleted 
	Manager(const Manager&) = delete;
	Manager& operator=(const Manager&) = delete;
public:
	void addRoom(std::unique_ptr<Room> room);
	void addRoom(std::string room);
	void searchDevice(std::string deviceID);
	bool isRoomExisting(std::string& roomName);
	void saveCurrentRoomsToFile(const std::string& fileName);
	void readRoomsFromFile(const std::string& filenName);
	void displayAllConnectedOrDisconnectedDevices(bool isConnected);
	void duplicateRoom(int roomIndex);

	std::vector<std::unique_ptr<Room>>& getAllRooms();

	// DESIGN_PATTERN_SINGLETON
	static Manager& getInstance();
	~Manager();
};

#endif // !__MANAGER
