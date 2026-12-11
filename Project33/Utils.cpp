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

//搜尋設備只是為了操作設備，並不需要取得設備的所有權。不需要改成 unique_ptr<Device>
/*
Device* findDevice(vector<unique_ptr<Device>>& devices, int id) {
	for (auto& c : devices) {
		Device* target = c.get();
		if (target->id == id) {
			return target;
		}
	}
	return nullptr;
}
*/

// (*it).get() 是取得smart pointer指到物件的位置->設備物件的位址 Device*
Device* findDevice(vector<unique_ptr<Device>>& devices, int id) {
	auto it = find_if(devices.begin(), devices.end(),
		[id](const unique_ptr<Device>& c) {
			return c->id == id;
		}
	);
	if (it != devices.end()) {
		return (*it).get();
	}


	return nullptr;
}

bool inputDeviceId(int& id) {

	cout << "請輸入要操作的 Device ID: ";
	
	return readInt(id);
}

Device* selectDevice(vector<unique_ptr<Device>>& devices) {
	int id;

	cout << "請輸入要操作的 Device ID: ";
	if (!readInt(id)) {
		return nullptr;
	}


	Device* target = findDevice(devices, id);
	if (!target) {
		cout << "找不到設備" << endl;
		return nullptr;
	}

	return target;

}


void addDevice(std::vector<std::unique_ptr<Device>>& devices,
	std::mutex& DeviceMutex) {

	unique_ptr<Device> newDevice;
	int id;
	string name;
	cout << "請輸入device id: ";

	if (!readInt(id)) {
		return;
	}
	cout << endl;
	cout << "請輸入device name: ";
	cin >> name;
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


	{
		lock_guard<mutex> guard(DeviceMutex);

		Device* target = findDevice(devices, id);
		if (target != nullptr) {
			cout << "id已存在" << endl;
			writeLog(LogLevel::WARNING,
				"Device ID " + to_string(id) + " 已存在");
			return;
		}

		devices.push_back(move(newDevice));
	}
	
	string log = "Device " + to_string(id) + " - " + name + " " + "新增成功";
	cout << "新增設備成功" << endl;
	writeLog(LogLevel::INFO, log);
}
/*
void addDevice(vector<unique_ptr<Device>>& devices) {
	int id;
	string name;
	cout << "請輸入device id: ";

	if (!readInt(id)) {
		return;
	}
	cout << endl;
	Device* target = findDevice(devices, id);
	if (target != nullptr) {
		cout << "id已存在" << endl;
		writeLog(LogLevel::WARNING,
			"Device ID " + to_string(id) + " 已存在");
		return;
	}

	cout << "請輸入device name: ";
	cin >> name;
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
	case 1:{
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

		devices.push_back(make_unique<Motor>(id, name, rpm));
		break;
	}
	case 2:{
		cout << "請輸入解析度 : ";
		cin >> resolution;
		cout << endl;
		devices.push_back(make_unique<Camera>(id, name, resolution));
		break;
	}
	default:
		cout << "無效的設備類型" << endl;
		writeLog(LogLevel::WARNING, "無效的設備類型");
		return;
	}
	string log = "Device " + to_string(id) + " - " + name + " " + "新增成功";
	cout << "新增設備成功" << endl;
	writeLog(LogLevel::INFO, log);
}
*/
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
/*
// iterator是指向unique_ptr  *it->unique_ptr **it->Device物件 Device& 設備物件本身
void deleteDevice(vector<unique_ptr<Device>>& devices) {
	int id;
	cout << "請輸入欲刪除的id : ";
	if (!readInt(id)) {
		return;
	}
	auto it = find_if(devices.begin(), devices.end(),
		[id](const unique_ptr<Device>& c) {
			return c->id == id;
		}
	);
	if (it != devices.end()) {
		string name = (*it)->name;
		devices.erase(it);
		cout << id << "刪除成功" << endl;
		writeLog(LogLevel::INFO, "Device " + to_string(id) + " - " + name + " 刪除成功");
		
	}
	else cout << "找不到設備" << endl;
	
	for (auto it = devices.begin(); it != devices.end(); it++) {
		//if((**it).id == id)
		if ((*it)->id == id) {
			string name = (*it)->name;
			devices.erase(it);
			cout <<id << "刪除成功" << endl;
			writeLog(LogLevel::INFO, "Device " + to_string(id) +" - "+name + " 刪除成功");
			return;
		}
	}
	cout << "找不到設備" << endl;
	
}
*/

void deleteDevice(
	vector<unique_ptr<Device>>& devices,
	mutex& deviceMutex) {
	int id;
	if (!inputDeviceId(id)) {
		return;
	}
	lock_guard<mutex> guard(deviceMutex);

	auto it = find_if(devices.begin(), devices.end(),
		[id](const unique_ptr<Device>& c) {
			return c->id == id;
		});
	if (it != devices.end()) {
		string name = (*it)->name;
		devices.erase(it);
		cout << id << "刪除成功" << endl;
		writeLog(LogLevel::INFO, "Device " + to_string(id) + " - " + name + " 刪除成功");
	}
	else cout << "找不到設備" << endl;
}

/*
void sortDevices(vector<unique_ptr<Device>>& devices) {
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
	switch (choice) {
	case 1 :
		sort(devices.begin(), devices.end(), [](const unique_ptr<Device>& a, const unique_ptr<Device>& b) {
			return a->id < b->id;
			}

		);
		break;
	case 2 :
		sort(devices.begin(), devices.end(), [](const unique_ptr<Device>& a, const unique_ptr<Device>& b) {
			return a->id > b->id;
			}

		);
		break;

	case 3:
		sort(devices.begin(), devices.end(), [](const unique_ptr<Device>& a, const unique_ptr<Device>& b) {
			return (a->name) < (b->name);
			}

		);
		break;
	case 4:
		sort(devices.begin(), devices.end(), [](const unique_ptr<Device>& a, const unique_ptr<Device>& b) {
			return (a->name) > (b->name);
			}

		);
		break;
	default:
		cout << "不合法的選項" << endl;
		return;
	}

	showDevices(devices);

}
*/

void sortDevices(std::vector<std::unique_ptr<Device>>& devices, 
	std::mutex& deviceMutex) {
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
	lock_guard<mutex> guard(deviceMutex);

	switch (choice) {
	case 1:
		sort(devices.begin(), devices.end(), [](const unique_ptr<Device>& a, const unique_ptr<Device>& b) {
			return a->id < b->id;
			}

		);
		break;
	case 2:
		sort(devices.begin(), devices.end(), [](const unique_ptr<Device>& a, const unique_ptr<Device>& b) {
			return a->id > b->id;
			}

		);
		break;

	case 3:
		sort(devices.begin(), devices.end(), [](const unique_ptr<Device>& a, const unique_ptr<Device>& b) {
			return (a->name) < (b->name);
			}

		);
		break;
	case 4:
		sort(devices.begin(), devices.end(), [](const unique_ptr<Device>& a, const unique_ptr<Device>& b) {
			return (a->name) > (b->name);
			}

		);
		break;
	default:
		cout << "不合法的選項" << endl;
		return;
	}

	showDevices(devices);
}


void updateDevice(std::vector<std::unique_ptr<Device>>& devices, std::mutex& DeviceMutex) {
	
	int id;

	cout << "請輸入設備id : ";
	if (!readInt(id)) {
		return;
	}
	cout << endl;

	enum class DeviceType {
		MOTOR,
		CAMERA,
		UNKNOWN
	};

	DeviceType type = DeviceType::UNKNOWN;


	//第一次critical section 搜尋設備，使用 dynamic_cast 判斷設備類型，將設備類型儲存在區域變數
	{
		lock_guard<mutex> guard(DeviceMutex);
		
		Device* target = findDevice(devices, id);
		if (target == nullptr) {
			cout << "找不到設備" << endl;
			return;
		}

		if (dynamic_cast<Motor*>(target) != nullptr) {
			type = DeviceType::MOTOR;
		}
		else if (dynamic_cast<Camera*>(target) != nullptr) {
			type = DeviceType::CAMERA;
		}
		else {
			type = DeviceType::UNKNOWN;
		}
	}

	int rpm;
	string resolution;
	
	if (type == DeviceType::MOTOR) {
		cout << "請輸入要將rpm設置為 : ";
		if (!readInt(rpm)) {
			return;
		}
	}
	else if (type == DeviceType::CAMERA) {
		cout << "請輸入要將解析度設置為 : ";

		if (!(cin >> resolution)) {
			cout << "輸入不合法" << endl;
			return;
		}
	}
	else {
		cout << "未知的設備類型" << endl;
		return;
	}
	bool success = false;
	string log;
	
	//第二次critical section 
	// 重新搜尋設備，再次確認設備類型，呼叫 setRPM() 或 setResolution()，複製需要的 Log 資訊
	{
		lock_guard<mutex> guard(DeviceMutex);
		//為什麼要再次宣告 target?
		//因為第一次的 target 是在第一個 Scope 裡面宣告的，離開 Scope 後就不能使用了
		Device* target = findDevice(devices, id);

		if (target == nullptr) {
			cout << "找不到設備" << endl;
			return;
		}

		if (type == DeviceType::MOTOR) {

			Motor* motor = dynamic_cast<Motor*>(target);

			if (motor == nullptr) {
				cout << "設備類型不符" << endl;
				return;
			}

			success = motor->setRPM(rpm);

			if (success) {
				log = "Device " + to_string(id)
					+ " - " + target->name
					+ " RPM 修改為 : " + to_string(rpm);
			}
			else {
				log = "RPM 參數不合法";
			}
		}

		else if (type == DeviceType::CAMERA) {
			Camera* camera = dynamic_cast<Camera*>(target);

			if (camera == nullptr) {
				cout << "設備類型不符" << endl;
				return;
			}

			success = camera->setResolution(resolution);

			if (success) {
				log = "Device " + to_string(id)
					+ " - " + target->name
					+ " 解析度修改為 : " + resolution;
			}
			else {
				log = "解析度參數不合法";
			}

		}
		else {

			log = "無效的設備類型";
		}
	}
	
	cout << log << endl;
	if (success) {
		writeLog(LogLevel::INFO, log);
	}
	else {
		
		writeLog(LogLevel::WARNING, log);
	}

}



/*void updateDevice(vector<unique_ptr<Device>>& devices) {

	int id;

	cout << "請輸入設備id : ";
	if (!readInt(id)) {
		return;
	}
	cout << endl;
	Device* target = findDevice(devices, id);
	if (target == nullptr) {
		cout << "找不到設備" << endl;
		return;
	}

	Motor* motor = dynamic_cast<Motor*>(target);
	Camera* camera = dynamic_cast<Camera*>(target);
	
	int rpm;
	string resolution;

	if (motor != nullptr) {
		cout << "請輸入要將rpm設置為 : ";
		if (!readInt(rpm)) {
			return;
		}
		if (motor->setRPM(rpm)) {
			cout << "Device " + to_string(id) + " - " + target->name
				+ " RPM 修改為 : " + to_string(rpm) << endl;
			writeLog(LogLevel::INFO,
				"Device " + to_string(id) + " - " + target->name
				+ " RPM 修改為 : " + to_string(rpm));
		}
		else {
			cout << "RPM 修改失敗" << endl;
			writeLog(LogLevel::WARNING, "RPM 參數不合法");
		}
		
	}
	else if (camera != nullptr) {
		cout << "請輸入要將解析度設置為 : ";
		
		if (!(cin >> resolution)) {
			cout << "輸入不合法" << endl;
			return;
		}

		if (camera->setResolution(resolution)) {
			cout << "Device " + to_string(id) + " - " + target->name
				+ " 解析度修改為 : " + resolution << endl;
			writeLog(LogLevel::INFO,
				"Device " + to_string(id) + " - " + target->name
				+ " 解析度修改為 : " + resolution);
		}
		else {
			cout << "解析度修改失敗" << endl;
			writeLog(LogLevel::WARNING, "解析度參數不合法");
		}
		
		
	}
	else {
		writeLog(LogLevel::WARNING, "修改不合法");
	}

}
*/