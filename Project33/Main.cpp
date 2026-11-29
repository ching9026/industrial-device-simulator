#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <iomanip>
#include <memory>
#include <utility>
using namespace std;


enum op {
	start = 0,
	show_status = 1,
	stop = 2,
	exitt = 3,
	trigger_error = 4,
	reset = 5,
	add_device=6,
	show_device=7
};

enum status {
	IDLE,
	RUNNING,
	ERROR
};

class Device {

private:
	status state = status::IDLE;

public:
	int id;
	string name;
	Device(int i,string n): id(i),name(n){}

	virtual ~Device() = default;

	void Trigger_error() {
		if (state == status::RUNNING) {
			cout << "機台發生異常" << endl;
			state = status::ERROR;
		}
		else {
			cout << "因為不是在RUNNING，所以目前不會出現異常狀態" << endl;
		}
		
	}

	void reset() {
		if (state == status::IDLE) {
			cout << "目前正在idle，不須再次reset" << endl;
		}
		else if(state==status::ERROR){
			state = status::IDLE;
			cout << "機台重置成功" << endl;
		}
		else {
			cout << "可以RUNNING代表不須reset" << endl;
		}
		
	}
	virtual bool start() {
		if (state == status::ERROR) {
			cout << "機台發生異常，無法啟動，請先 Reset" << endl;
			return false;
		}
		else if (state == status::RUNNING) {
			cout << "目前正在RUNNING，不須再次start" << endl;
			return false;
		}
		else {
			state = status::RUNNING;
			cout <<name << " 開始運轉" << endl;
			return true;
		}
	}
	virtual void stop() {
		if (state == status::ERROR) {
			cout << "機台發生異常，無法停止，請先 Reset" << endl;
		}
		else if(state==status::RUNNING){
			state = status::IDLE;
			cout << "暫時停止" << endl;
		}
		else {
			cout << "目前就正在IDLE" << endl;
		}

	}
	void show_status() const { //代表此成員函式不能修改物件的一般成員變數
		switch (state) {
		case status::IDLE:
			cout << "目前狀態: IDLE" << endl;
			
			break;
		case status::RUNNING:
			cout << "目前狀態: RUNNING" << endl;
			
			break;
		case status:: ERROR:
			cout << "目前狀態: ERROR" << endl;
			break;
		}
	}

	void show() const { //拿掉 endl，改用 setw 對齊欄位，讓游標停在同一行
		cout << left << setw(6) << id
			<< setw(15) << name;
	}
};

class Motor: public Device {
private:
	int rpm;
public:
	Motor(int i,string n,int r): Device(i,n),rpm(r){}

	void setRPM(int r) {
		if (r < 0) {
			cout << "參數不合法" << endl;
			return;
		}
		else rpm = r;
	}
	void showRPM () const {
		cout << rpm << endl;

	}

	bool start() override {
		
		if (Device::start()) {
			cout << "目前轉速 : " << rpm << " RPM" << endl;
			return true;
		}
		return false;
	}
};
class Camera :public Device {
private:
	string resolution;
public:
	Camera(int i, string n,string s): Device(i,n),resolution(s){}

	void setResolution(string c) {
		resolution = c;
	}

	void capture() const {
		cout << "正在擷取影像，解析度 : "<< resolution << endl;
	}


	bool start() override {
		if(Device::start()){
			cout << "相機解析度 : " << resolution << endl;
			return true;
		}
		return false;
	}
};


void menu() {
	cout << "請輸入數字0~7決定接下來的Action" << endl;
	cout << "0代表start" << endl;
	cout << "1代表show_status" << endl;
	cout << "2代表stop" << endl;
	cout << "3代表exit" << endl;
	cout << "4代表發生異常" << endl;
	cout << "5代表reset" << endl;
	cout << "6新增設備" << endl;
	cout << "7顯示所有設備" << endl;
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

Device* findDevice(vector<Device>& devices, int id) {

	for (auto& c : devices) {
		if (c.id == id) {
			return &c;
		}
	}
	return nullptr;
}


Device* selectDevice(vector<Device>& devices) {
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
	
	int main(){
	int num;
	int id;
	string name;
	vector<Device> device;
	
	menu();
	while (true) {
		cout << "請輸入您決定的Action: ";
		if (!readInt(num)) {
			continue;
		}
		if (num < 0 || num>7 ) {
			cout << "無效輸入，請重新選擇0~7的數字" << endl;
			cout << endl;
			continue;
		}
		

		switch (num) {
			case op::start: {
				Device* target = selectDevice(device);
				if (target!=nullptr) 
					target->start();
				break;
			}
			
			case op::show_status: {
				Device* target = selectDevice(device);
				if (target != nullptr)
					target->show_status();
				break;
			}
			case op::stop:{
				Device* target = selectDevice(device);
				if (target != nullptr)
					target->stop();
				break;
			}
			case op::exitt:
				cout << "結束" << endl;
				return 0;
				
			case op::trigger_error:{
				Device* target = selectDevice(device);
				if (target != nullptr)
					target->Trigger_error();
				break;
			}
			case op::reset:{
				Device* target = selectDevice(device);
				if (target != nullptr)
					target->reset();
				break;
			}
			case op::add_device:{
				cout << "請輸入device id: ";
				
				if (!readInt(id)) {
					continue;
				}
				cout << endl;
				Device* target = findDevice(device, id);
				if (target != nullptr) {
					cout << "id已存在" << endl;
					break;
				}

				cout << "請輸入device name: ";
				cin >> name;
				cout << endl;
				

				device.emplace_back(id, name);
				cout << "新增設備成功" << endl;
				break;
			}
			case op::show_device:
				cout << "所有的設備" << endl;

				cout << left << setw(6) << "ID"
					<< setw(15) << "Name"
					<< "Status" << endl;
				cout << string(30, '-') << endl;
				// 走訪並讀取物件（加上 const & 避免複製整個物件）
				for (const auto& c : device) {
					c.show();
					c.show_status();
				}
				break;
		}

		
	}
	
	}
	
