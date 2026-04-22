#include "Device.hpp"
#include "Manager.hpp"
#include <string>
#ifndef __DOORLOCK
#define __DOORLOCK
#pragma once

class DoorLock : public Device
{
private:
	std::string lastOpenedBy;
	bool locked;
public:
	DoorLock(std::string deviceID, std::string manufacturer, std::string name, bool status, bool connectionStatus, std::string lastOpenedBy, bool locked);

	void interactionEvent(Validator& validatorInstance) override;
	void viewInfo(bool showAllDetails) override;
	void editInfo(Manager& managerInstance, Validator& validatorInstance, int selectedRoomIndex) override;
	void printEditableDeviceAttributes();
	void changeLockedStatus(Validator& validatorInstance);

	std::string getLastOpenedBy();
	bool getLockedStatus();

	void setLastOpenedBy(std::string lastOpenedBy);
	void setLockedStatus(bool lockedStatus);
};

#endif // !__DOORLOCK
