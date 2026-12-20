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
#include <string>
#include <utility>  // std::move
#include <cmath>
using namespace std;


void saveDevices(const vector<unique_ptr<Device>>& devices,
				 const string& filename) {
	ofstream file(filename);
	if (!file.is_open()) {
		cout << "檔案無法開啟" << endl;
		return;
	}

	for (auto& c : devices) {
		file << c->serialize() << endl;
	}

	file.close();
}

vector<string> splitCSV(const string& message) {

	vector<string> fields;

	stringstream ss(message);
	string field;
	while (getline(ss, field, ',')) {
		fields.push_back(field);
	}
	if (!message.empty() && message.back() == ',') {
		fields.push_back("");
	}
	return fields;
}

bool parseInt(const string& text, int& result) {
	try {
		size_t pos;
		int value = stoi(text, &pos);

		if (pos != text.length()) return false;

		result = value;
		return true;
	}
	catch (const exception& e) {
		return false;
	}
}

bool parseDouble(const string& text, double& result) {

	try {
		size_t pos;
		double value = stod(text, &pos);

		if (pos != text.length()) return false;

		if (!isfinite(value)) return false;

		result = value;

		return true;
	}
	catch (const exception&) {
		return false;
	}
}

bool parseHistory(const vector<string>& fields,
	DeviceHistory& history) {

	if (fields.size() != 11) return false;

	DeviceHistory temp;

	// 解析累積運轉時間
	if (!parseDouble(fields[4], temp.totalRunTimeSeconds))
		return false;

	// 解析總異常次數
	if (!parseInt(fields[5], temp.faultStats.totalFaultCount))
		return false;

	// TODO 1：解析 fields[6] 到過熱次數
	if (!parseInt(fields[6], temp.faultStats.overheatCount))
		return false;

	if (!parseInt(fields[7], temp.faultStats.manualFaultCount))
		return false;
	
	if (!parseInt(fields[8], temp.faultStats.recoverySuccessCount))
		return false;

	if (!parseInt(fields[9], temp.faultStats.recoveryFailureCount))
		return false;

	if (fields[10] != "0" && fields[10] != "1")
		return false;

	temp.autoRecoveryEnabled = (fields[10] == "1");

	history = temp;

	return true;
}

void loadDevices(vector<unique_ptr<Device>>& devices,
				const string& filename) {
	string message;
	ifstream file(filename);
	if (!file.is_open()) {
		cout << "檔案無法開啟" << endl;
		return;
	}
	while (getline(file, message)) {
		try { //找不合法的輸入

			vector<string> fields = splitCSV(message);

			if (fields.size() != 4 && fields.size() != 11) {
				cout << "資料欄位數量錯誤" << endl;
				continue;
			}

			bool hasEmptyField = any_of(
				fields.begin(),
				fields.end(),
				[](const string& c) {
					return c.empty();
				}
			);

			if (hasEmptyField) {
				cout << "欄位不得為空" << endl;
				continue;
			}
			int deviceId;

			if (!parseInt(fields[1], deviceId)) {
				cout << "ID格式錯誤" << endl;
				continue;
			}
			bool idExists = any_of(
				devices.begin(),
				devices.end(),
				[deviceId](const unique_ptr<Device>& c) {
					return c->getId() == deviceId;
				}
			);

			if (idExists) {
				cout << deviceId << "已存在" << endl;
				continue;
			}

			unique_ptr<Device> newDevice;

			
			if (fields[0] == "Motor") {
				
				int rpm;
				if (!parseInt(fields[3], rpm)) {
					cout << "數字格式錯誤" << endl;
					continue;
				}

				if (rpm < 0) {
					cout << "rpm的值不得小於0" << endl;
					continue;
				}
				
				newDevice = make_unique<Motor>(deviceId, fields[2], rpm);
			}
			else if (fields[0] == "Camera") {
				newDevice = make_unique<Camera>(deviceId, fields[2], fields[3]);
			}
			else {
				cout << "未知的設備類型" << endl;
				continue;

			}
			// 新版格式才需要還原歷史資料
			if (fields.size() == 11) {
				DeviceHistory history;

				if (!parseHistory(fields, history)) {
					cout << "歷史資料格式錯誤" << endl;
					continue;
				}

				if (!newDevice->restoreHistory(history)) {
					cout << "歷史資料不合法" << endl;
					continue;
				}
			}

			devices.push_back(move(newDevice));
		}
		catch(const exception& e){
			cout << "資料解析失敗 : " << message << endl;
			cout <<"錯誤原因 : " << e.what() << endl;
		}
		
	}
}