#pragma once
#include "Device.h"
#include <vector>
#include <memory>
void saveDevices(const std::vector<std::unique_ptr<Device>>& devices);
void loadDevices(std::vector<std::unique_ptr<Device>>& devices);