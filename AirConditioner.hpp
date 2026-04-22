#ifndef __AIR_CONDITIONER
#define __AIR_CONDITIONER
#pragma once

#include "Device.hpp"
#include "Manager.hpp"
#include <string>

// Forward declaration to avoid circular dependency
class Validator;

class AirConditioner : public Device {
private:
    int temperature;

public:
    AirConditioner(std::string deviceID,
        std::string manufacturer,
        std::string name,
        bool status,
        bool connectionStatus,
        int temperature);

    void interactionEvent(Validator& validatorInstance) override;
    void viewInfo(bool showAllDetails) override;
    void editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex) override;
    void printEditableDeviceAttributes() override;
    void changeTemperature(Validator& validatorInstance);

    int getTemperature();

    void setTemperature(int temperature);
};

#endif // __AIR_CONDITIONER