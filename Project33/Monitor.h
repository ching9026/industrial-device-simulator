#pragma once
#include <atomic>
#include <mutex>
#include <memory>
#include <vector>

#include "Device.h"


void monitorTask(std::atomic<bool>& running,
	const std::vector<std::unique_ptr<Device>>&devices,
	std::mutex& deviceMutex);