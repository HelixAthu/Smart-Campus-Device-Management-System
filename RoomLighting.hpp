#include "Device.hpp"
#include "Manager.hpp"
#include <string>
#ifndef __ROOMLIGHTING
#define __ROOMLIGHTING
#pragma once

class RoomLighting : public Device
{
private:
	int brightnessLevel;
public:
	RoomLighting(std::string deviceID, std::string manufacturer, std::string name, bool status, bool connectionStatus, int brightnessLevel);
	
	void interactionEvent(Validator& validatorInstance) override;
	void viewInfo(bool showAllDetails) override;
	void editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex) override;
	void printEditableDeviceAttributes() override;
	void changeBrightness(Validator& validatorInstance);

	int getBrightnessLevel();

	void setBrightnessLevel(int brightnessLevel);
};

#endif // !__ROOMLIGHTING
