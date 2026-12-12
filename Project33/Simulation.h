#pragma once

#include <atomic>
#include <vector>
#include <memory>
#include <mutex>

#include "Device.h"
#include "DeviceManager.h"
void simulationTask(
    std::atomic<bool>& running,
    DeviceManager& manager
);