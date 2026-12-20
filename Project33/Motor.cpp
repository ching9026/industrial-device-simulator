#include "Motor.h"
#include <iostream>
#include <iomanip>
#include <random>
#include <algorithm>


#include <sstream>    // stringstream
#include <algorithm>  // max()
#include "Logger.h"   // writeLog()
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
		actualRPM = rpm;
		cout << "目前轉速 : " << rpm << " RPM" << endl;
		return true;
	}
	return false;
}

//物件轉換成可以儲存或傳輸的資料格式
string Motor::serialize() const{
	string message;

	message = "Motor," + to_string(getId()) + ","
		+ getName() + ","
		+ to_string(rpm) + ","
		+ Device::serializeHistory();
	
	
	return message;
}

void Motor::show() const { //拿掉 endl，改用 setw 對齊欄位，讓游標停在同一行
	Device::show();
	//如果想保留兩位小數，又想保留單位，可以使用之前學過的 stringstream
	stringstream ss;

	ss << fixed << setprecision(2)
		<< getTemperature() << "°C";


	cout << left
		<< setw(15) << (to_string(rpm) + " RPM")
		<< setw(15) << (to_string(getActualRPM()) + " RPM")
		<< setw(12) << ss.str() ;
		
}

int Motor::getActualRPM() const {

	return actualRPM;
}

double Motor::getTemperature() const{

	return temperature;
}

void Motor::simulate() {
	
	if(Device::getState() == status::RUNNING) {
		int noise = dist(gen);
		double change = temp(gen);

		actualRPM = max(0,rpm + noise);
		temperature += change;

		if (temperature >= maxTemperature) {

			triggerError(FaultType::OVERHEAT,"溫度過高，目前溫度: "
				+ to_string(temperature) + "°C");
			
			actualRPM = 0;
		}

	}
	else {
		actualRPM = 0;	

		if (temperature > minTemperature) {
			temperature = max(minTemperature, temperature - coolingRate);
		}
		
	}
}

bool Motor::isRecoveryConditionMet() const {

	return temperature <= restartTemperature;

}