#include "Camera.h"
#include <iostream>
#include <iomanip>

#include <sstream>    // stringstream
#include <algorithm>  // max()
#include "Logger.h"   // writeLog()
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

	if (Device::getState() == status::IDLE) {

		if (temperature > restartTemperature) {
			writeLog(LogLevel::WARNING,
				"Device " + to_string(getId()) + " " + getName()
				+ " 啟動失敗，溫度過高"
				+ "，目前溫度: " + to_string(temperature)
				+ "，允許啟動溫度: " + to_string(restartTemperature));
			return false;
		}

	}

	
	if (Device::start()) {
		actualFPS = baseFPS;
		cout << "相機解析度 : " << resolution << endl;
		return true;
	}
	return false;
}
string Camera::serialize() const {
	string message;

	message = "Camera," + to_string(getId()) + ","
		+ getName() + ","
		+ resolution + ","
		+ Device::serializeHistory();


	return message;

}

void Camera::show() const { //拿掉 endl，改用 setw 對齊欄位，讓游標停在同一行
	Device::show();

	stringstream ss;
	ss << fixed << setprecision(2)
		<< getTemperature() << "°C";

	cout << left
		<< setw(15) << (resolution)
		<< setw(15) << (to_string(getActualFPS()) + " FPS")
		<< setw(12) << ss.str();


}

double Camera::getActualFPS() const {

	return actualFPS;

}
double Camera::getTemperature() const {

	return temperature;

}

void Camera::simulate() {

	if (Device::getState() == status::RUNNING) {
		actualFPS = baseFPS + fpsDist(gen);
		temperature += tempDist(gen);

		if (temperature >= maxTemperature) {

			triggerError(FaultType::OVERHEAT,"溫度過高，目前溫度: "
				+ to_string(temperature) + "°C");

			actualFPS = 0;
		}

	}
	else {
		actualFPS = 0;
		if (temperature > minTemperature) {
			temperature = max(minTemperature, temperature - coolingRate);
		}
	}

}

bool Camera::isRecoveryConditionMet() const {

	return temperature <= restartTemperature;

}