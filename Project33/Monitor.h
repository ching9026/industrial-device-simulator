#pragma once
#include <atomic>
#include <mutex>
#include <memory>
#include <vector>

#include "DeviceManager.h"

void monitorTask(
    std::atomic<bool>& running,
    const DeviceManager& manager
);