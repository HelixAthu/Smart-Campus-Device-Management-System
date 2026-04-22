#include <iostream>
#include "Manager.hpp"
#include "Room.hpp"
#include "Device.hpp"
#include "AirConditioner.hpp"
#include "DoorLock.hpp"
#include "Projector.hpp"
#include "RoomLighting.hpp"
#include "SecurityCamera.hpp"
#include <vector>
#include <string>
#include <cctype>
#include "Menu.hpp"
#include "Validator.hpp"


// constants made to avoid magic numbers in the code and make it more readable and maintainable
static const int ARRAY_INDEX_CHANGER = 1;
static const int MIN_MENU_INDEX = 1;
static const int MIN_ROOM_NUMBER = 1;
static const int MIN_DEVICE_NUMBER = 1;
static const int MAX_DEVICE_SELECTION_MENU_OPTION = 5;
static const int MIN_DEVICE_SELECTION_MENU_OPTION = 1;
static const int MIN_ROOM_OPTIONS_INDEX = 1;


const std::vector<std::string> Menu::mainMenuOptions = {
    "Exit System",
    "View all rooms and device data",
    "Enter a room",
    "View all connected devices",
    "View all disconnected devices",
    "Save current state",
    "Add a room",
    "Search for a device"
};

const std::vector<std::string> Menu::roomSelectionMenuOptions = {
    " Exit To main menu",
    " Change room name",
    " View all devices",
    " Add a device",
    " Remove a device",
    " Edit a device attribute",
    " Switch on all devices",
    " Switch off all devices",
    " Interact with a device",
    "View information of a selected device",
    "Duplicate room"
};


enum RoomSelectionMenuOptions {
    EXIT_TO_MAIN_MENU_OPTION = 1,
    CHANGE_ROOM_NAME_OPTION = 2,
    VIEW_ALL_DEVICES_OPTION = 3,
    ADD_DEVICE_OPTION = 4,
    REMOVE_DEVICE_OPTION = 5,
    EDIT_DEVICE_ATTRIBUTE_OPTION = 6,
    SWITCH_ON_ALL_DEVICES_OPTION = 7,
    SWITCH_OFF_ALL_DEVICES_OPTION = 8,
    INTERACT_WITH_DEVICE_OPTION = 9,
    VIEW_SELECTED_DEVICE_INFO_OPTION = 10,
    DUPLICATE_ROOM_OPTION = 11
};

enum MainMenuOptions {
    EXIT_SYSTEM_OPTION = 1,
    SHOW_ROOMS_AND_DEVICES_OPTION = 2,
    ENTER_ROOM_OPTION = 3,
    SHOW_CONNECTED_DEVICES_OPTION = 4,
    SHOW_DISCONNECTED_DEVICES_OPTION = 5,
    SAVE_STATE_OPTION = 6,
    ADD_ROOM_OPTION = 7,
    SEARCH_DEVICE_OPTION = 8
};

enum DeviceSelectionMenuOptions {
    MAKE_AC_OPTION = 1,
    MAKE_ROOM_LIGHTING_OPTION = 2,
    MAKE_PROJECTOR_OPTION = 3,
    MAKE_DOOR_LOCK_OPTION = 4,
    MAKE_SECURITY_CAMERA_OPTION = 5
};



Menu::Menu() 
{
	// Get depenedencies and run the system
    std::cout << "\nMain menu online\n";
    Manager& managerInstance = Manager::getInstance();
    Validator& validatorInstance = Validator::getInstance();

    while (runMainMenu(managerInstance, validatorInstance));
}


Menu& Menu::getInstance()
{
    static std::unique_ptr<Menu> instance(new Menu());
    return *instance;
}


Menu::~Menu() {}


void Menu::mainMenuBanner()
{
    std::cout << "\n\n************************************************************************************************";
    std::cout << "\n************************************************************************************************";
    std::cout << "\n***********************************---SMART CAMPUS SYSTEM---************************************";
    std::cout << "\n************************************************************************************************";
    std::cout << "\n***Instructions: Please follow the instructions given in the interface to navigate the system***";
    std::cout << "\n************************************************************************************************";
    std::cout << "\n************************************************************************************************\n";
}


void Menu::showMenu(const std::vector<std::string>& options)
{
    for (int i = 0; i < options.size(); i++)
    {
        std::cout << (i + ARRAY_INDEX_CHANGER) << ". " << (options)[i] << std::endl;
    }
}


// Call functions based on the menu options 
bool Menu::runMainMenu(Manager& managerInstance, Validator& validatorInstance)
{
    mainMenuBanner();
    showMenu(mainMenuOptions);

    int selectedItem = validatorInstance.chosenItem(mainMenuOptions.size(), MIN_MENU_INDEX, "number");

    switch (selectedItem)
    {
    case EXIT_SYSTEM_OPTION:
        std::cout << "\n..System shutting down\n";
        return false;
        break;
    case SHOW_ROOMS_AND_DEVICES_OPTION:
        std::cout << "\nShowing all rooms and device data\n";
        showAllRoomsAndDevices(managerInstance, true);
        break;
    case ENTER_ROOM_OPTION:
        std::cout << "\nPlease select a room to enter\n";
        roomSelectionMenu(managerInstance, validatorInstance, false);
        break;
    case SHOW_CONNECTED_DEVICES_OPTION:
        std::cout << "\nViewing all connected and disconnected devices\n";
		managerInstance.displayAllConnectedOrDisconnectedDevices(true);
        break;
    case SHOW_DISCONNECTED_DEVICES_OPTION:
		std::cout << "\nViewing all disconnected devices\n";
		managerInstance.displayAllConnectedOrDisconnectedDevices(false);
		break;
    case SAVE_STATE_OPTION:
        std::cout << "\nSaving current state to 'datafile.txt'\n";
		managerInstance.saveCurrentRoomsToFile("datafile.txt");
        break;
	case ADD_ROOM_OPTION: 
		std::cout << "\nAdding a new room\n";
		managerInstance.addRoom(validatorInstance.getValidSingleNameInput("room"));
        break;
	case SEARCH_DEVICE_OPTION:
		std::cout << "\nSearching for a device\n";
		managerInstance.searchDevice(validatorInstance.getValidSingleNameInput("device ID"));
    default:
        break;
    }

    return true;
}


// Dedicated Room selection menu wrapper
void Menu::roomSelectionMenu(Manager& managerInstance, Validator& validatorInstance, bool showDevices)
{
    showAllRoomsAndDevices(managerInstance, showDevices);

    int selectedRoomIndex = validatorInstance.chosenItem(managerInstance.getAllRooms().size(), MIN_ROOM_NUMBER, "room");

    selectedRoomMenu(managerInstance, validatorInstance,selectedRoomIndex - ARRAY_INDEX_CHANGER);
}


// Wrapper function to updae the room name and dependent device IDs
void Menu::updateRoomName(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
    std::cout << "\nPlease enter a new name for the room\n";
	std::string roomName = validatorInstance.getValidSingleNameInput("room");

    if (!managerInstance.isRoomExisting(roomName))
    {
        managerInstance.getAllRooms()[selectedRoomIndex]->setRoomName(roomName);

        for (int i = 0; i < managerInstance.getAllRooms()[selectedRoomIndex]->getDevices().size(); i++)
        {
            managerInstance.getAllRooms()[selectedRoomIndex]->getDevices()[i]->setDeviceID(
                managerInstance.getAllRooms()[selectedRoomIndex]->getRoomName() + "." + managerInstance.getAllRooms()[selectedRoomIndex]->getDevices()[i]->getName()    // Update the device IDs with the new room name
            );
        }
	}
    else
    {
        std::cout << "\nA room with the name '" << roomName << "' already exists\n";
    }
}

// Validates and removes a device based on the available devices in the room
void Menu::deviceRemoverWrapper(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
    if (hasDevices(managerInstance, selectedRoomIndex))
    {
        std::cout << "\nChoose a device to remove\n";

        managerInstance.getAllRooms()[selectedRoomIndex]->removeDevice(selectAvailableDevicesMenu(managerInstance, selectedRoomIndex, validatorInstance));

		std::cout << "\nDevice removed\n";
    }
}


// Validates and edits a device based on the available devices in the room, and the editable attributes of the device type
void Menu::deviceEditorWrapper(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
    std::cout << "\nChoose a device to edit its' attributes\n";
    if (hasDevices(managerInstance, selectedRoomIndex))
    {
        managerInstance.getAllRooms()[selectedRoomIndex]->getDevices()[selectAvailableDevicesMenu(managerInstance, selectedRoomIndex, validatorInstance)]->editInfo(managerInstance, validatorInstance, selectedRoomIndex);
    }
}

// Validates and interacts with a device based on the available devices in the room, and the interaction event of the device type
void Menu::interactDeviceWrapper(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
    if (hasDevices(managerInstance, selectedRoomIndex))
    {
        std::cout << "\nChoose a device to interact with\n";
        managerInstance.getAllRooms()[selectedRoomIndex]->getDevices()[selectAvailableDevicesMenu(managerInstance, selectedRoomIndex, validatorInstance)]->interactionEvent(validatorInstance);
	}
}

// Shows the information of a selected device based on it's availabilitiy
void Menu::viewDeviceInfoWrapper(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
    if (hasDevices(managerInstance, selectedRoomIndex))
    {
        std::cout << "\nChoose a device to view its' information\n";
        managerInstance.getAllRooms()[selectedRoomIndex]->getDevices()[selectAvailableDevicesMenu(managerInstance, selectedRoomIndex, validatorInstance)]->viewInfo(true);
    }
}


// Call functions based on menu options
void Menu::selectedRoomMenu(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex)
{
    std::cout << "\nEntering room " << managerInstance.getAllRooms()[selectedRoomIndex]->getRoomName() << "\n";
    showMenu(roomSelectionMenuOptions);

    int selectedOption = validatorInstance.chosenItem(roomSelectionMenuOptions.size(), MIN_ROOM_OPTIONS_INDEX, "number");

    switch (selectedOption)
    {
    case EXIT_TO_MAIN_MENU_OPTION:
        std::cout << "\n..Returning to main menu\n";
        break;
    case CHANGE_ROOM_NAME_OPTION:
        std::cout << "\nPlease enter a new name for the room\n";
		updateRoomName(managerInstance, validatorInstance, selectedRoomIndex);
        break;
    case VIEW_ALL_DEVICES_OPTION:
        managerInstance.getAllRooms()[selectedRoomIndex]->displayDevices(false);
        break;
    case ADD_DEVICE_OPTION:
        std::cout << "\nChoose a device to add\n";
		deviceSelectionMenu(managerInstance, selectedRoomIndex, validatorInstance);
        break;
    case REMOVE_DEVICE_OPTION:
		deviceRemoverWrapper(managerInstance, validatorInstance, selectedRoomIndex);
        break;
    case EDIT_DEVICE_ATTRIBUTE_OPTION:
		deviceEditorWrapper(managerInstance, validatorInstance, selectedRoomIndex);
        break;
    case SWITCH_ON_ALL_DEVICES_OPTION:
        std::cout << "\nSwitching on all devices\n";
        managerInstance.getAllRooms()[selectedRoomIndex]->activateAllDevices();
        break;
    case SWITCH_OFF_ALL_DEVICES_OPTION:
        std::cout << "\nSwitching off all devices\n";
        managerInstance.getAllRooms()[selectedRoomIndex]->deactivateAllDevices();
        break;
	case INTERACT_WITH_DEVICE_OPTION:
		interactDeviceWrapper(managerInstance, validatorInstance, selectedRoomIndex);
		break;
    case VIEW_SELECTED_DEVICE_INFO_OPTION:
		viewDeviceInfoWrapper(managerInstance, validatorInstance, selectedRoomIndex);
        break;
	case DUPLICATE_ROOM_OPTION:
		std::cout << "\nDuplicating room\n";
		managerInstance.duplicateRoom(selectedRoomIndex);
		break;
    default:
        break;
    }
}


// Shows all rooms and devices 
void Menu::showAllRoomsAndDevices(Manager& managerInstance, bool showDevices)
{
    for (int i = 0; i < managerInstance.getAllRooms().size(); i++)
    {
        std::cout << "\n" << (i + ARRAY_INDEX_CHANGER) << ". Room: "
            << managerInstance.getAllRooms()[i]->getRoomName()
            << " [ID: "
            << managerInstance.getAllRooms()[i]->getRoomID()
            << "]";

        if (showDevices)
        {
            std::cout << "\nDevices:\n";

            for (int j = 0; j < managerInstance.getAllRooms()[i]->getDevices().size(); j++)
            {
                std::cout << (j + ARRAY_INDEX_CHANGER) << ".";
                managerInstance.getAllRooms()[i]->getDevices()[j]->viewInfo(true);
                std::cout << "\n---------------------------\n";
            }
        }
    }
}


bool Menu::hasDevices(Manager& managerInstance, int selectedRoomIndex)
{
    if (!managerInstance.getAllRooms()[selectedRoomIndex]->getDevices().empty())
    {
        return true;
    }
    std::cout << "\nRoom empty";
    return false;
}


// Shows a menu and returns a selected device index based on the available devices in the room
int Menu::selectAvailableDevicesMenu(Manager& managerInstance, int selectedRoomIndex, Validator& validatorInstance)
{
	std::cout << "\nPlease select a device";
    managerInstance.getAllRooms()[selectedRoomIndex]->displayDevices(false);

    int selectedOption = validatorInstance.chosenItem(managerInstance.getAllRooms()[selectedRoomIndex]->getDevices().size(), MIN_DEVICE_NUMBER, "device");

    return selectedOption - ARRAY_INDEX_CHANGER;
}


// Call functions based on device type selection
void Menu::deviceSelectionMenu(Manager& managerInstance, int selectedRoomIndex, Validator& validatorInstance)
{
    Device::printDeviceTypes();
    int selectedDeviceType = validatorInstance.chosenItem(MAX_DEVICE_SELECTION_MENU_OPTION, MIN_DEVICE_SELECTION_MENU_OPTION, "device type");

    switch (selectedDeviceType)
    {
    case MAKE_AC_OPTION:
        Device::deviceMaker("AirConditioner", managerInstance, validatorInstance, selectedRoomIndex);
        break;
    case MAKE_ROOM_LIGHTING_OPTION:
        Device::deviceMaker("RoomLighting", managerInstance, validatorInstance, selectedRoomIndex);
        break;
    case MAKE_PROJECTOR_OPTION:
        Device::deviceMaker("Projector", managerInstance, validatorInstance, selectedRoomIndex);
        break;
    case MAKE_DOOR_LOCK_OPTION:
        Device::deviceMaker("DoorLock", managerInstance, validatorInstance, selectedRoomIndex);
        break;
    case MAKE_SECURITY_CAMERA_OPTION:
        Device::deviceMaker("SecurityCamera", managerInstance, validatorInstance, selectedRoomIndex);
        break;
    default:
        break;
    }
}