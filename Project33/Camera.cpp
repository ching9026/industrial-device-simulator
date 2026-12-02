#include "Camera.h"
#include <iostream>
using namespace std;

Camera::Camera(int i, string n, string s) : Device(i, n), resolution(s) {}

void Camera::setResolution(string c) {
	resolution = c;
}

void Camera::capture() const {
	cout << "正在擷取影像，解析度 : " << resolution << endl;
}


bool Camera::start()  {
	if (Device::start()) {
		cout << "相機解析度 : " << resolution << endl;
		cout << name << " 正在運轉" << endl;
		return true;
	}
	return false;
}
string Camera::serialize() const {
	string message;

	message = "Camera," + to_string(id) + "," + name + "," + resolution;


	return message;

}