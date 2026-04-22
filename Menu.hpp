#include <iostream>
#include "Manager.hpp"
#include "Room.hpp"
#include "Device.hpp"
#include "AirConditioner.hpp"
#include "DoorLock.hpp"
#include "Projector.hpp"
#include "RoomLighting.hpp"
#include "SecurityCamera.hpp"
#include <memory>
#include <vector>
#include <string>
#include <cctype>
#include "Validator.hpp"
#ifndef __MENU
#define __MENU
#pragma once

class Menu
{
public:
	static const std::vector<std::string> mainMenuOptions;
	static const std::vector<std::string> roomSelectionMenuOptions;
private:
	// Private constructor prevents direct instantiation 
	Menu();

	// Copy constructor and assignment operator deleted 
	Menu(const Menu&) = delete;
	Menu& operator=(const Menu&) = delete;
public:
	void mainMenuBanner();
	void showMenu(const std::vector<std::string>& options);
	void showAllRoomsAndDevices(Manager& managerInstance, bool showDevices);
	void roomSelectionMenu(Manager& managerInstance, Validator& validatorInstance, bool showDevices);
	void selectedRoomMenu(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);
	void deviceSelectionMenu(Manager& managerInstance, int selectedRoomIndex, Validator& validatorInstance);
	void updateRoomName(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);
	void deviceRemoverWrapper(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);
	void deviceEditorWrapper(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);
	void interactDeviceWrapper(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);
	void viewDeviceInfoWrapper(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);
	int selectAvailableDevicesMenu(Manager& managerInstance, int selectedRoomIndex, Validator& validatorInstance);
	bool hasDevices(Manager& managerInstance, int selectedRoomIndex);
	bool runMainMenu(Manager& managerInstance, Validator& validatorInstance);

	// DESIGN_PATTERN_SINGLETON
	static Menu& getInstance();
	~Menu();
};

#endif // !__MENU
