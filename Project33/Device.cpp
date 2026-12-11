#include "Device.h"
#include <iostream>
#include <iomanip>
#include <string>


using namespace std;


Device::Device(int i, string n) : id(i), name(n) {}

void Device::Trigger_error(const string& reason) {
	
	if (state == status::RUNNING) {
		state = status::ERROR;

		auto endTime = chrono::steady_clock::now();
		auto elapsed = endTime - startTime;

		totalRunTime += elapsed;

		logevent(LogLevel::ERROR, "機台發生異常，原因: " + reason);
	}
	else {
		logevent(LogLevel::WARNING, "因為不是在RUNNING，所以目前不會出現異常狀態");
	}

}

void Device::reset() {
	
	if (state == status::IDLE) {
		logevent(LogLevel::WARNING, "目前正在idle，不須再次reset");
	}
	else if (state == status::ERROR) {
		state = status::IDLE;
		logevent(LogLevel::INFO, "機台重置成功");
	}
	else {
		logevent(LogLevel::WARNING, "可以RUNNING代表不須reset");
	}

}

bool Device::start() {
	
	if (state == status::ERROR) {
		logevent(LogLevel::WARNING, "機台發生異常，無法啟動，請先 Reset");
		return false;
	}
	else if (state == status::RUNNING) {

		logevent(LogLevel::WARNING, "目前正在RUNNING，不須再次start");
		return false;
	}
	else {
		startTime = chrono::steady_clock::now();
		state = status::RUNNING;
		logevent(LogLevel::INFO, "開始運轉");
		return true;
	}
}
void Device::stop() {
	
	if (state == status::ERROR) {
		logevent(LogLevel::WARNING, "機台發生異常，無法執行停止操作，請先 Reset");
	}
	else if (state == status::RUNNING) {
		state = status::IDLE;

		auto endTime = chrono::steady_clock::now();
		auto elapsed = endTime - startTime;

		totalRunTime += elapsed;

		logevent(LogLevel::INFO, "暫時停止");
	}
	else {
		logevent(LogLevel::WARNING, "目前就正在IDLE");
	}

}
void Device::show_status() const { //代表此成員函式不能修改物件的一般成員變數
	switch (state) {
	case status::IDLE:
		cout << "目前狀態: IDLE" << endl;

		break;
	case status::RUNNING:
		cout << "目前狀態: RUNNING" << endl;

		break;
	case status::ERROR:
		cout << "目前狀態: ERROR" << endl;
		break;
	}
}

void Device::show() const { //拿掉 endl，改用 setw 對齊欄位，讓游標停在同一行
	cout << left << setw(8) << id
		<< setw(22) << name;
}

void Device::logevent (LogLevel level, const string& message) const {
	string log = "Device " + to_string(id) + " - " + name + " " + message;
	cout << log << endl;
	writeLog(level, log);
}

status Device::getState() const {
	return state;
}

double Device::getTotalRunTime() const {

	auto total = totalRunTime;

	if (state == status::RUNNING) {

		auto endTime = chrono::steady_clock::now();
		auto elapsed = endTime - startTime;

		total += elapsed;


	}
	return chrono::duration<double>(total).count();
}