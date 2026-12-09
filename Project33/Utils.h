#pragma once
#include "Device.h"
#include "Camera.h"
#include "Motor.h"
#include <vector>
#include <memory>
#include <mutex>


void menu();
bool readInt(int& value);
Device* findDevice(std::vector<std::unique_ptr<Device>>& devices, int id);
Device* selectDevice(std::vector<std::unique_ptr<Device>>& devices);
//void addDevice(std::vector<std::unique_ptr<Device>>& devices);
void addDevice(std::vector<std::unique_ptr<Device>>&devices,std::mutex& DeviceMutex);
void showDevices(const std::vector<std::unique_ptr<Device>>& device);

//void deleteDevice(std::vector<std::unique_ptr<Device>>& devices);
void deleteDevice(
    std::vector<std::unique_ptr<Device>>& devices,
    std::mutex& deviceMutex
);
Device* findDevice(std::vector<std::unique_ptr<Device>>& devices, int id);

//void sortDevices(std::vector<std::unique_ptr<Device>>& devices);
void sortDevices(std::vector<std::unique_ptr<Device>>& devices,std::mutex& deviceMutex);
//void updateDevice(std::vector<std::unique_ptr<Device>>& devices);
void updateDevice(std::vector<std::unique_ptr<Device>>& devices,std::mutex& DeviceMutex);
bool inputDeviceId(int& id);