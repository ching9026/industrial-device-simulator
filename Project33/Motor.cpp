#include "Motor.h"
#include <iostream>

using namespace std;

Motor::Motor(int i, string n, int r) : Device(i, n), rpm(r) {}

void Motor::setRPM(int r) {
	if (r < 0) {
		cout << "參數不合法" << endl;
		return;
	}
	else rpm = r;
}
void Motor::showRPM() const {
	cout << rpm << endl;

}

bool Motor::start() {

	if (Device::start()) {
		cout << "目前轉速 : " << rpm << " RPM" << endl;
		cout << name << " 正在運轉" << endl;
		return true;
	}
	return false;
}

//物件轉換成可以儲存或傳輸的資料格式
string Motor::serialize() const{
	string message;

	message = "Motor,"+to_string(id) + "," + name + "," + to_string(rpm);
	
	
	return message;
}