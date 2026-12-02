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
	show_history=8
};


int main() {
	/*Motor motor(1, "motor", 1000);
	cout << motor.serialize() << endl;
	Camera camera(2, "camera", "1920x1080");
	cout << camera.serialize() << endl;*/

	/*string message = "MOTOR,1,motor,1000";
	stringstream ss(message);
	
	string type,id, name,rpm;
	getline(ss, type, ',');
	getline(ss, id, ',');
	getline(ss, name, ',');
	getline(ss, rpm, ',');
	int deviceId = stoi(id);
	int motorRpm = stoi(rpm);

	//ss >> type >> id >> name >> rpm; 這只能適用在資料用空白分隔
	cout << type << "," << deviceId << "," << name << "," << motorRpm << endl;
*/



	
	int num;
	vector<unique_ptr<Device>> device;

	loadDevices(device);
	menu();
	while (true) {
		cout << "請輸入您決定的Action: ";
		if (!readInt(num)) {
			continue;
		}
		if (num < 0 || num>8) {
			cout << "無效輸入，請重新選擇0~8的數字" << endl;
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

		}
		
		

	}
}