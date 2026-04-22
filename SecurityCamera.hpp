#include "Device.hpp"
#include "Manager.hpp"
#include <string>
#ifndef __SECURITY_CAMERA
#define __SECURITY_CAMERA
#pragma once

class SecurityCamera : public Device
{
public:
	static const std::vector<std::string> powerSupplyList;
	static const std::vector<std::string> cameraQualitiesList;
private:
	std::string power;
	std::string quality;
public:
	SecurityCamera(std::string deviceID, std::string manufacturer, std::string name, bool status, bool connectionStatus, std::string power, std::string quality);

	void interactionEvent(Validator& validatorInstance) override;
	void viewInfo(bool showAllDetails) override;
	void editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex) override;
	void printEditableDeviceAttributes() override;
	void changePower(Validator& validatorInstance, const std::vector<std::string>& powerSupplyList);
	void changeQuality(Validator& validatorInstance, const std::vector<std::string>& cameraQualitiesList);

	std::string getPower();
	std::string getQuality();

	void setPower(std::string power);
	void setQuality(std::string quality);
};

#endif // !__SECURITY_CAMERA
