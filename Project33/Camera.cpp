#include "Camera.h"
#include <iostream>
#include <iomanip>
using namespace std;

Camera::Camera(int i, string n, string s) : Device(i, n), resolution(s) {}

bool Camera::setResolution(const string& c) {
	
	if (c.empty()) {
		return false;
	}
	resolution = c;

	return true;
}

void Camera::capture() const {
	cout << "正在擷取影像，解析度 : " << resolution << endl;
}


bool Camera::start()  {
	if (Device::start()) {
		cout << "相機解析度 : " << resolution << endl;
		return true;
	}
	return false;
}
string Camera::serialize() const {
	string message;

	message = "Camera," + to_string(id) + "," + name + "," + resolution;


	return message;

}

void Camera::show() const { //拿掉 endl，改用 setw 對齊欄位，讓游標停在同一行
	Device::show();

	cout << left
		<< setw(20) << (resolution);

}