#pragma once
#include "Device.h"
#include <vector>
#include <memory>
#include <string>
void saveDevices(const std::vector<std::unique_ptr<Device>>& devices,
                 const std::string& filename = "device.txt");
void loadDevices(std::vector<std::unique_ptr<Device>>& devices,
                 const std::string& filename = "device.txt");
std::vector<std::string> splitCSV(const std::string& message);
bool parseInt(const std::string& text, int& result);
bool parseDouble(const std::string& text, double& result);

bool parseHistory(const std::vector<std::string>& fields,
    DeviceHistory& history);