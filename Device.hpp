#ifndef __DEVICE
#define __DEVICE
#pragma once

#include <string>
#include <memory>
#include <vector>

// Forward declarations to avoid circular dependencies
class Manager;
class Validator;

class Device {
public:
    static const int NUM_OF_BASE_ATTRIBUTES = 5;
    static const std::vector<std::string> deviceTypes;
    static const std::string baseDeviceAttributes[NUM_OF_BASE_ATTRIBUTES];

    Device(std::string deviceID,
        std::string manufacturer,
        std::string name,
        bool status,
        bool connectionStatus,
        std::string deviceType);

    static void deviceMaker(std::string deviceType, Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);
    static std::string getValidDeviceName(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);

    virtual void interactionEvent(Validator& validatorInstance);
    virtual void viewInfo(bool showAllDetails);
    virtual void printEditableDeviceAttributes();
    virtual void editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);

    void activate();
    void deactivate();

    static void printDeviceTypes();

    std::string getDeviceID();
    std::string getManufacturer();
    std::string getName();
    std::string getDeviceType();
    bool getStatus();
    bool getConnectionStatus();
    static const std::vector<std::string>& getDeviceTypes();

    void setDeviceID(std::string deviceID);
    void setName(std::string name);
    void setConnectionStatus(bool connectionStatus);

    void changeName(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex);
    void changeConnectionStatus(Validator& validatorInstance);
    void changeManufacturer(Validator& validatorInstance);

protected:
    std::string deviceID;
    std::string manufacturer;
    std::string name;
    std::string deviceType;
    bool status = false;
    bool connectionStatus = true;

private:
    static void addAC(Manager& managerInstance, Validator& validatorInstance,
        int selectedRoomIndex, std::string roomName, std::string deviceName);

    static void addRoomLighting(Manager& managerInstance, Validator& validatorInstance,
        int selectedRoomIndex, std::string roomName, std::string deviceName);

    static void addProjector(Manager& managerInstance, Validator& validatorInstance,
        int selectedRoomIndex, std::string roomName, std::string deviceName);

    static void addDoorLock(Manager& managerInstance, Validator& validatorInstance,
        int selectedRoomIndex, std::string roomName, std::string deviceName);

    static void addSecurityCamera(Manager& managerInstance, Validator& validatorInstance,
        int selectedRoomIndex, std::string roomName, std::string deviceName);
};

#endif // __DEVICE