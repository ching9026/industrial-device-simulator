#pragma once
#include "Device.h"
#include "Camera.h"
#include "Motor.h"
#include "DeviceManager.h"
#include <vector>
#include <memory>
#include <mutex>


void menu();
bool readInt(int& value);


void addDevice(DeviceManager& manager);
void showDevices(const std::vector<std::unique_ptr<Device>>& device);
void deleteDevice(DeviceManager& manager);
void sortDevices(DeviceManager& manager);
void updateDevice(DeviceManager& manager);
bool inputDeviceId(int& id);

void setAutoRecovery(DeviceManager& manager);
void resetRetryCount(DeviceManager& manager);