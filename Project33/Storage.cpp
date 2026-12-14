#include "Storage.h"
#include "Device.h"
#include "Motor.h"
#include "Camera.h"
#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <exception>
#include <algorithm>
using namespace std;


void saveDevices(const vector<unique_ptr<Device>>& devices) {
	ofstream file("device.txt");
	if (!file.is_open()) {
		cout << "檔案無法開啟" << endl;
		return;
	}

	for (auto& c : devices) {
		file << c->serialize() << endl;
	}

	file.close();
}

void loadDevices(vector<unique_ptr<Device>>& devices) {
	string message;
	ifstream file("device.txt");
	if (!file.is_open()) {
		cout << "檔案無法開啟" << endl;
		return;
	}
	while (getline(file, message)) {
		try { //找不合法的輸入
			stringstream ss(message);
			string type, id, name, value;

			if (!getline(ss, type, ',') ||
				!getline(ss, id, ',') ||
				!getline(ss, name, ',') ||
				!getline(ss, value, ',')) {
				
				cout << "資料欄位有不完整的地方" << endl;
				continue;
			}
			if (type.empty() || id.empty() ||
				name.empty() || value.empty()) {
				cout << "欄位不得為空" << endl;
				continue;
			}
			if (!ss.eof()) {
				cout << "資料包含多餘欄位" << endl;
				continue;
			}

			size_t pos1;
			int deviceId = stoi(id,&pos1);
			if (pos1 != id.length()) {
				cout << "數字格式錯誤" << endl;
				continue;
			}

			/*
			Storage 真的需要取得 Device* 嗎？
			if (findDevice(devices, deviceId)) {
				cout << deviceId << "已存在" << endl;
				continue;
			}
			*/

			bool exists = any_of(
				devices.begin(),
				devices.end(),
				[deviceId](const unique_ptr<Device>& c) {
					return c->id == deviceId;
				}
			);

			if (exists) {
				cout << deviceId << "已存在" << endl;
				continue;
			}

			
			if (type == "Motor") {
				size_t pos;
				int rpm = stoi(value,&pos);
				if (pos != value.length()) {
					cout << "數字格式錯誤" << endl;
					continue;
				}

				if (rpm < 0) {
					cout << "rpm的值不得小於0" << endl;
					continue;
				}
				
				unique_ptr<Motor> p1 = make_unique<Motor>(deviceId, name, rpm);
				devices.push_back(move(p1));
			}
			else if (type == "Camera") {
				unique_ptr<Camera> p1 = make_unique<Camera>(deviceId, name, value);
				devices.push_back(move(p1));
			}
			else {
				cout << "未知的設備類型" << endl;

			}
		}
		catch(const exception& e){
			cout << "資料解析失敗 : " << message << endl;
			cout <<"錯誤原因 : " << e.what() << endl;
		}
		
	}
}