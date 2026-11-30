#include <iostream>
#include <vector>
#include <memory>
#include <fstream>

//"Motor.h"和"Camera.h"不用放在main 因為建立 Motor 的邏輯已移到 Utils.cpp
#include "Device.h"
#include "Utils.h"
#include "Logger.h"
using namespace std;


enum op {
	start = 0,
	show_status = 1,
	stop = 2,
	exitt = 3,
	trigger_error = 4,
	reset = 5,
	add_device = 6,
	show_device = 7
};


int main() {
	
	/*ofstream file("device.log", ios::app);
	file << "System started" << endl;
	file << "Motor started" << endl;
	file << "Camera started" << endl;
	file.close();*/

	writeLog("System started");
	writeLog("Logger test");

	//// ios::app -> 新的資料會寫在檔案的尾端，而不會覆蓋原本的內容
	//ofstream file("device.log", ios::app);
	//int rpm;
	//if (!file.is_open()) {
	//	cout << "檔案開啟失敗" << endl;
	//	return 1; //程式執行失敗
	//}
	//

	//while (cin >> rpm) {
	//	if (rpm < 0) {
	//		cout << "rpm不可是負數" << endl;
	//		continue;
	//	}
	//	file << "Motor RPM: " << rpm << endl;
	//}
	//file.close();


	/*int num;
	vector<unique_ptr<Device>> device;

	menu();
	while (true) {
		cout << "請輸入您決定的Action: ";
		if (!readInt(num)) {
			continue;
		}
		if (num < 0 || num>7) {
			cout << "無效輸入，請重新選擇0~7的數字" << endl;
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
		}


	}*/
}