#include <iostream>
#include <vector>
#include <memory>
#include <sstream>
#include <string>
#include <thread>
#include <functional>
#include <atomic>
#include <random>



//"Motor.h"和"Camera.h"不用放在main 因為建立 Motor 的邏輯已移到 Utils.cpp
#include "Device.h"
#include "Utils.h"
#include "Logger.h"
#include "Storage.h"
#include "httplib.h"
#include "json.hpp"
#include "ApiClient.h"
#include "Monitor.h"
#include "Simulation.h"
using namespace std;
using json = nlohmann::json;


enum op {
	start = 0,
	show_status = 1,
	stop = 2,
	exitt = 3,
	trigger_error = 4,
	reset = 5,
	add_device = 6,
	show_device = 7,
	show_history = 8,
	delete_device = 9,
	sort_device = 10,
	update_device = 11
};




int main() {



	/*
	getDevicesFromServer();

	updateDeviceStatus(1, "RUNNING");

	getDevicesFromServer();
	*/


	int num;
	vector<unique_ptr<Device>> device;
	mutex deviceMutex;

	loadDevices(device);

	atomic <bool> running{ true };
	thread monitor(monitorTask, ref(running), cref(device), ref(deviceMutex));
	thread simulation(simulationTask, ref(running), ref(device), ref(deviceMutex));

	menu();
	while (true) {
		cout << "請輸入您決定的Action: ";
		if (!readInt(num)) {
			continue;
		}
		if (num < 0 || num>11) {
			cout << "無效輸入，請重新選擇0~11的數字" << endl;
			cout << endl;
			continue;
		}


		switch (num) {
		case op::start: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			lock_guard<mutex> guard(deviceMutex);

			//Device* target = selectDevice(device);
			Device* target = findDevice(device, id);
			if (target != nullptr) {
				target->start();
			}
			break;
		}

		case op::show_status: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			lock_guard<mutex> guard(deviceMutex);

			Device* target = findDevice(device, id);
			if (target != nullptr)
				target->show_status();
			break;
		}
		case op::stop: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			lock_guard<mutex> guard(deviceMutex);
			Device* target = findDevice(device, id);
			if (target != nullptr)
				target->stop();
			break;
		}
		case op::exitt:

			running.store(false);
			monitor.join();
			simulation.join();
			saveDevices(device);
			cout << "結束" << endl;
			return 0;

		case op::trigger_error: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			lock_guard<mutex> guard(deviceMutex);
			Device* target = findDevice(device, id);
			if (target != nullptr)
				target->Trigger_error();
			break;
		}
		case op::reset: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			lock_guard<mutex> guard(deviceMutex);
			Device* target = findDevice(device, id);
			if (target != nullptr)
				target->reset();
			break;
		}
		case op::add_device: {
			addDevice(device, deviceMutex);
			break;
		}

		case op::show_device: {
			lock_guard<mutex> guard(deviceMutex);
			showDevices(device);
			break;
		}
		case op::show_history:
			showLogs();
			break;

		case op::delete_device:
			deleteDevice(device, deviceMutex);
			break;

		case op::sort_device:
			sortDevices(device, deviceMutex);
			break;

		case op::update_device:
			updateDevice(device, deviceMutex);
			break;



		}


	}

}