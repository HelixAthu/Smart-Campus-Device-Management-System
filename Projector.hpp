#include "Device.hpp"
#include "Manager.hpp"
#include <string>
#ifndef __PROJECTOR
#define __PROJECTOR
#pragma once

class Projector : public Device
{
public:
	static const std::vector<std::string> projectorIputTypes;
private:
	std::string inputType;
	int brightnessLevel;
public:
	Projector(std::string deviceID, std::string manufacturer, std::string name, bool status, bool connectionStatus, std::string inputType, int brightnessLevel);
	
	void interactionEvent(Validator& validatorInstance) override;
	void viewInfo(bool showAllDetails) override;
	void editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex) override;
	void printEditableDeviceAttributes() override;
	void changeInputType(Validator& validatorInstance);
	void changeBrightness(Validator& validatorInstance);

	std::string getInputType();
	int getBrightnessLevel();

	void setInputType(std::string inputType);
	void setBrightnessLevel(int brightnessLevel);
};

#endif // !__PROJECTOR
