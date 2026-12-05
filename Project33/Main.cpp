#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <string>


//"Motor.h"和"Camera.h"不用放在main 因為建立 Motor 的邏輯已移到 Utils.cpp
#include "Device.h"
#include "Utils.h"
#include "Logger.h"
#include "Storage.h"
#include "httplib.h"
#include "json.hpp"
#include "ApiClient.h"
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
	update_device =11
};


int main() {

	/*/getDevicesFromServer();

	addDeviceToServer(6, "Motor6", 3500);

	getDevicesFromServer();*/

	
	int num;
	vector<unique_ptr<Device>> device;

	loadDevices(device);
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
			Device* target = selectDevice(device);
			if (target != nullptr)
				target->start();
			break;
		}

		case op::show_status: {
			Device* target = selectDevice(device);
			if (target != nullptr)
				target->show_status();
			break;
		}
		case op::stop: {
			Device* target = selectDevice(device);
			if (target != nullptr)
				target->stop();
			break;
		}
		case op::exitt:
			cout << "結束" << endl;
			saveDevices(device);
			return 0;

		case op::trigger_error: {
			Device* target = selectDevice(device);
			if (target != nullptr)
				target->Trigger_error();
			break;
		}
		case op::reset: {
			Device* target = selectDevice(device);
			if (target != nullptr)
				target->reset();
			break;
		}
		case op::add_device: {
			addDevice(device);
			break;
		}

		case op::show_device:
			showDevices(device);
			break;
		case op::show_history:
			showLogs();
			break;

		case op::delete_device:
			deleteDevice(device);
			break;

		case op::sort_device:
			sortDevices(device);
			break;

		case op::update_device:
			updateDevice(device);
			break;



		}
		

	}
	
}