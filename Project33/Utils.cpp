#include "Utils.h"
#include <iostream>
#include <limits>
#include <memory>
#include <iomanip>
#include <algorithm>
#include <mutex>

#include "Logger.h"
#include "Device.h"
using namespace std;


void menu() {
	cout << "請輸入數字0~11決定接下來的Action" << endl;
	cout << "0代表start" << endl;
	cout << "1代表show_status" << endl;
	cout << "2代表stop" << endl;
	cout << "3代表exit" << endl;
	cout << "4代表發生異常" << endl;
	cout << "5代表reset" << endl;
	cout << "6新增設備" << endl;
	cout << "7顯示所有設備" << endl;
	cout << "8顯示log歷史紀錄" << endl;
	cout << "9刪除設備" << endl;
	cout << "10排序設備" << endl;
	cout << "11更新設備的內容" << endl;
	cout << "12設定自動恢復功能" << endl;
	cout << "13重置設備重試次數" << endl;
	cout << "14啟用緊急停止" << endl;
	cout << "15解除緊急停止" << endl;
	cout << "16查看設備健康資訊" << endl;
}

bool readInt(int& value) {
	if (!(cin >> value)) {
		cout << "無效輸入，請不要輸入和數字無關的內容" << endl;
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n'); //清掉殘留的非數字字元
		return false;
	}
	return true;
}


bool inputDeviceId(int& id) {

	cout << "請輸入要操作的 Device ID: ";
	
	return readInt(id);
}


void addDevice(DeviceManager& manager) {

	unique_ptr<Device> newDevice;
	int id;
	string name;
	cout << "請輸入device id: ";

	if (!readInt(id)) {
		return;
	}
	cout << endl;
	cout << "請輸入device name: ";
	if (!(cin >> name)) return;
	cout << endl;

	cout << "請選擇設備類型 :" << endl;
	cout << "1. Motor" << endl;
	cout << "2. Camera" << endl;
	int choice, rpm;
	string resolution;
	cout << endl;
	cout << "請選擇 : ";
	if (!readInt(choice)) {
		return;
	}
	
	switch (choice) {
	case 1: {
		cout << "請輸入RPM : ";
		if (!readInt(rpm)) {
			return;
		}
		cout << endl;
		if (rpm < 0) {
			cout << "轉速不可為負數" << endl;
			writeLog(LogLevel::WARNING, "轉速不可為負數");
			return;
		}
		newDevice = make_unique<Motor>(id, name, rpm);
		break;
	}
	case 2: {
		cout << "請輸入解析度 : ";
		cin >> resolution;
		cout << endl;

		newDevice = make_unique<Camera>(id, name, resolution);
		break;
	}
	default:
		cout << "無效的設備類型" << endl;
		writeLog(LogLevel::WARNING, "無效的設備類型");
		return;
	}

	manager.addDevice(move(newDevice));
}

//是要pass by reference 不是pass by value，原因是:unique_ptr 不允許複製，因為它只能有一個擁有者。
void showDevices(const vector<unique_ptr<Device>>& device) { //const限制不能修改vector
	cout << "所有的設備" << endl;

	cout << left << setw(8) << "ID"
		<< setw(22) << "Name"
		<< setw(15) << "Target"
		<< setw(15) << "Actual"
		<< setw(12) << "Temp"
		<< setw(14) <<"Runtime(s)"
		<< "Status" << endl;
	cout << string(100, '-') << endl;
	// 走訪並讀取物件（加上 const & 避免複製整個物件）
	for (const auto& c : device) {
		c->show();

		cout << fixed << setprecision(2)
			<< setw(14) << (to_string(c->getTotalRunTime())+" s");

		c->show_status();
	}
}

//iterator是指向unique_ptr  *it->unique_ptr **it->Device物件 Device& 設備物件本身
void deleteDevice(DeviceManager& manager){
	int id;
	if (!inputDeviceId(id)) {
		return;
	}
	manager.deleteDevice(id);
}

void sortDevices(DeviceManager& manager) {
	int choice;

	cout << "請選擇排序方式： " << endl;
	cout << "1. 依照設備 ID 升冪排序" << endl;
	cout << "2. 依照設備 ID 降冪排序" << endl;
	cout << "3. 依照設備名稱升冪排序" << endl;
	cout << "4. 依照設備名稱降冪排序" << endl;

	cout << "請輸入選項：";
	if (!readInt(choice)) {
		return;
	}

	SortOrder order;
	//如果直接用static_cast<SortOrder>(choice)，就會對應到錯誤的排序方式，因為enum預設從0開始
	switch (choice) {
	case 1:
		order = SortOrder::ID_ASC;
		break;
	case 2:
		order = SortOrder::ID_DESC;
		break;

	case 3:
		order = SortOrder::NAME_ASC;
		break;
	case 4:
		order = SortOrder::NAME_DESC;
		break;
	default:
		cout << "不合法的選項" << endl;
		return;
	}

	

	if (!manager.sortDevices(order)) return;

	manager.showDevices();
}

//第一次critical section 搜尋設備，使用 dynamic_cast 判斷設備類型，將設備類型儲存在區域變數
//第二次critical section 
// 重新搜尋設備，再次確認設備類型，呼叫 setRPM() 或 setResolution()，複製需要的 Log 資訊
//為什麼要再次宣告 target?
//因為第一次的 target 是在第一個 Scope 裡面宣告的，離開 Scope 後就不能使用了
void updateDevice(DeviceManager& manager) {
	
	int id;

	cout << "請輸入設備id : ";
	if (!readInt(id)) {
		return;
	}
	cout << endl;


	DeviceType type = manager.getDeviceType(id);

	switch (type) {
	case DeviceType::MOTOR: {
		cout << "請輸入要將rpm設置為 : ";

		int rpm;
		if (!readInt(rpm)) {
			return;
		}
		manager.updateMotorRPM(id,rpm);
		break;
	}

	case DeviceType::CAMERA: {
		string resolution;
		cout << "請輸入要將解析度設置為 : ";

		if (!(cin >> resolution)) {
			cout << "輸入不合法" << endl;
			return;
		}
		manager.updateCameraResolution(id, resolution);
		break;
	}

	case DeviceType::NOT_FOUND:
		cout << "設備類型不符" << endl;
		return;

	case DeviceType::UNKNOWN:
		cout << "未知的設備類型" << endl;
		return;
	}

}

void setAutoRecovery(DeviceManager& manager) {
	int id;
	int choice;
	
	if (!inputDeviceId(id)) return;

	cout << "1.啟用自動恢復" << endl;
	cout << "2.關閉自動恢復" << endl;

	cout << "請輸入選項 : ";

	if(!readInt(choice)) return;

	if (choice != 1 && choice != 2) {
		cout << "無效選項" << endl;
		return;
	}

	bool option = (choice == 1);

	
	if (manager.setAutoRecoveryEnabled(id, option)) {
		if (option) {
			cout << "啟用自動恢復成功 !" << endl;
		}
		else {
			cout << "關閉自動恢復成功" << endl;
		}
	}
	else {
		cout << "找不到設備，設定失敗 !" << endl;
	}

}

void resetRetryCount(DeviceManager& manager) {
	int id;
	
	if (!inputDeviceId(id)) return;
	
	if (manager.resetDeviceRetryCount(id)) {
		cout << "重置重試次數成功" << endl;
	}
	else {
		cout << "找不到設備" << endl;
	}
	

}