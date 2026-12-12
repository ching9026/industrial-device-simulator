
#include <iostream>
#include <atomic>
#include <chrono>
#include <thread>
#include <vector>
#include <memory>
#include <functional>

#include "Logger.h"
#include "Monitor.h"
using namespace std;

void monitorTask(
	std::atomic<bool>& running,
	const DeviceManager& manager) {

	while (running.load()) {
		
		DeviceStatistics stats = manager.getStatistics();

		

		string log;
		log = "Monitor - Total: " + to_string(stats.totalCount) +
			", IDLE: " + to_string(stats.idleCount) +
			", RUNNING: " + to_string(stats.runningCount) +
			", ERROR: " + to_string(stats.errorCount);
		writeLog(LogLevel::INFO, log);
		this_thread::sleep_for(chrono::milliseconds(5000));
	}

}
