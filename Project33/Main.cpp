#include <iostream>
#include <thread>
#include <functional>
#include <atomic>



//"Motor.h"和"Camera.h"不用放在main 因為建立 Motor 的邏輯已移到 Utils.cpp
#include "Utils.h"
#include "Logger.h"
#include "Monitor.h"
#include "Simulation.h"
#include "DeviceManager.h"
#include "Test.h"
using namespace std;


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
	update_device = 11,
	set_auto_recovery = 12,
	reset_retry_count = 13,
	emergency_stop = 14,
	release_emergency_stop = 15,
	show_device_health = 16
};




int main() {

	constexpr bool TEST_MODE = false;

	if (TEST_MODE) {
		return runAllTests() ? 0 : 1;
	}


	DeviceManager manager;

	int num;

	manager.load();

	atomic <bool> running{ true };
	thread monitor(monitorTask, ref(running), cref(manager));
	thread simulation(simulationTask, ref(running), ref(manager));

	menu();
	while (true) {
		cout << "請輸入您決定的Action: ";
		if (!readInt(num)) {
			continue;
		}
		if (num < 0 || num>16) {
			cout << "無效輸入，請重新選擇0~16的數字" << endl;
			cout << endl;
			continue;
		}


		switch (num) {
		case op::start: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			manager.startDevice(id);
			break;
		}

		case op::show_status: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			manager.showDeviceStatus(id);
			break;
		}
		case op::stop: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			manager.stopDevice(id);
			break;
		}
		case op::exitt:

			running.store(false);
			monitor.join();
			simulation.join();
			manager.save();
			cout << "結束" << endl;
			return 0;

		case op::trigger_error: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			manager.triggerError(id);
			break;
		}
		case op::reset: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}
			manager.resetDevice(id);
			break;
		}
		case op::add_device: {
			addDevice(manager);
			break;
		}

		case op::show_device: {
			manager.showDevices();
			break;
		}
		case op::show_history:
			showLogs();
			break;

		case op::delete_device:
			deleteDevice(manager);
			break;

		case op::sort_device:
			sortDevices(manager);
			break;

		case op::update_device:
			updateDevice(manager);
			break;

		case op::set_auto_recovery:
			setAutoRecovery(manager);
			break;

		case op::reset_retry_count:
			resetRetryCount(manager);
			break;
		case op::emergency_stop: {
			if (manager.activateEmergencyStop()) {
				cout << "緊急停止已啟用" << endl;
			}
			else {
				cout << "目前已處於緊急停止狀態" << endl;
			}
			break;
		}

		case op::release_emergency_stop: {
			if (manager.releaseEmergencyStop()) {
				cout << "緊急停止已解除，請手動啟動設備" << endl;
			}
			else {
				cout << "目前未啟用緊急停止" << endl;
			}
			break;
		}

		case op::show_device_health: {
			int id;
			if (!inputDeviceId(id)) {
				break;
			}

			manager.showDeviceHealth(id);
			break;
		}

		}


	}

}