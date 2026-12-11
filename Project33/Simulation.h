#pragma once

#include <atomic>
#include <vector>
#include <memory>
#include <mutex>
#include "Device.h"

void simulationTask(
    std::atomic<bool>& running,
    std::vector<std::unique_ptr<Device>>& devices,
    std::mutex& deviceMutex
);