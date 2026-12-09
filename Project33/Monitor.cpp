#include "Monitor.h"
#include <iostream>
#include <atomic>
#include <chrono>
#include <thread>
#include <vector>
#include <memory>
#include <functional>
#include "Logger.h"
using namespace std;

/*
void monitorTask(atomic<bool>& running) {

	while(running.load()) {
		writeLog(LogLevel::INFO, "Monitor Thread is running");
		this_thread::sleep_for(chrono::milliseconds(5000));
	}


}
*/

void monitorTask(
	atomic<bool>& running,
	const vector<unique_ptr<Device>>& devices,
	mutex& deviceMutex) {

	

	while (running.load()) {
		// TODO：之後加入設備監控邏輯
		int totalCount=0, idleCount=0, runningCount=0, errorCount=0;

		{
			lock_guard<mutex> guard(deviceMutex);

			totalCount = devices.size();

			for (const auto& c : devices) {
				switch (c->getState()) {
				case IDLE:
					idleCount++;
					break;
				case RUNNING:
					runningCount++;
					break;
				case ERROR:
					errorCount++;
					break;
				}
			}
		}
		string log;
		log = "Monitor - Total: " + to_string(totalCount) +
			", IDLE: " + to_string(idleCount) +
			", RUNNING: " + to_string(runningCount) +
			", ERROR: " + to_string(errorCount);
		writeLog(LogLevel::INFO, log);
		this_thread::sleep_for(chrono::milliseconds(5000));
	}

}
