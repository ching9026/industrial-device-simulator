#include "Motor.h"
#include <iostream>
#include <iomanip>
using namespace std;

Motor::Motor(int i, string n, int r) : Device(i, n), rpm(r) {}

bool Motor::setRPM(int r) {
	if (r < 0) {
		return false;
	}

	rpm = r;
	return true;
}
void Motor::showRPM() const {
	cout << rpm << endl;

}

bool Motor::start() {

	if (Device::start()) {
		cout << "目前轉速 : " << rpm << " RPM" << endl;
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

void Motor::show() const { //拿掉 endl，改用 setw 對齊欄位，讓游標停在同一行
	Device::show();

	cout << left
		<< setw(20) << (to_string(rpm) + " RPM");

}